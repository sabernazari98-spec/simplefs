#include <linux/module.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/buffer_head.h>
#include <linux/uaccess.h>
#include <linux/crc32.h>
#include <linux/mount.h>
#include <linux/ioctl.h>
#include <linux/slab.h>

#define FS_NAME "simplefs"

#define MAGIC 0x53424653
#define MAX_FILES 8
#define FILE_SIZE 512
#define DATA_START 20
#define SB_BACKUP 10

/* ================= SUPERBLOCK ================= */
struct simplefs_superblock {
    uint32_t magic;
    uint32_t version;
    uint32_t file_count;
    uint32_t checksum;
};

/* ================= FILE META ================= */
struct simplefs_file {
    char name[16];
    int used;
    int sectors;
    int start;
};

static struct simplefs_file files[MAX_FILES];

/* ================= IOCTL ================= */
#define SIMPLEFS_MAGIC 's'
#define IOCTL_RESET   _IO(SIMPLEFS_MAGIC, 1)
#define IOCTL_ERASE   _IO(SIMPLEFS_MAGIC, 2)
#define IOCTL_META    _IO(SIMPLEFS_MAGIC, 3)
#define IOCTL_MAP     _IO(SIMPLEFS_MAGIC, 4)

/* ================= CHECKSUM ================= */
static uint32_t calc(struct simplefs_superblock *sb)
{
    sb->checksum = 0;
    return crc32(0, sb, sizeof(*sb));
}

/* ================= FILE OPS ================= */
static int find(const char *name)
{
    int i;
    for (i = 0; i < MAX_FILES; i++)
        if (files[i].used && !strcmp(files[i].name, name))
            return i;
    return -1;
}

static int alloc(const char *name)
{
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (!files[i].used) {
            files[i].used = 1;
            strncpy(files[i].name, name, 16);
            files[i].start = DATA_START + i;
            files[i].sectors = 1;
            return i;
        }
    }
    return -1;
}

/* ================= READ ================= */
static ssize_t fs_read(struct file *file, char __user *buf,
                       size_t len, loff_t *ppos)
{
    struct buffer_head *bh;
    int idx = find(file->f_path.dentry->d_name.name);

    if (idx < 0)
        return -ENOENT;

    bh = sb_bread(file->f_inode->i_sb, files[idx].start);
    return simple_read_from_buffer(buf, len, ppos,
                                   bh->b_data, FILE_SIZE);
}

/* ================= WRITE ================= */
static ssize_t fs_write(struct file *file, const char __user *buf,
                        size_t len, loff_t *ppos)
{
    struct buffer_head *bh;
    char *kbuf;
    int idx;

    if (len > FILE_SIZE)
        len = FILE_SIZE;

    kbuf = kmalloc(FILE_SIZE, GFP_KERNEL);
    if (!kbuf)
        return -ENOMEM;

    if (copy_from_user(kbuf, buf, len))
        return -EFAULT;

    idx = find(file->f_path.dentry->d_name.name);
    if (idx < 0)
        idx = alloc(file->f_path.dentry->d_name.name);

    bh = sb_bread(file->f_inode->i_sb, files[idx].start);

    memset(bh->b_data, 0, FILE_SIZE);
    memcpy(bh->b_data, kbuf, len);

    mark_buffer_dirty(bh);
    sync_dirty_buffer(bh);

    brelse(bh);
    kfree(kbuf);
    return len;
}

/* ================= IOCTL ================= */
static long fs_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    int i;

    switch (cmd) {

    case IOCTL_RESET:
        memset(files, 0, sizeof(files));
        printk(KERN_INFO "simplefs: RESET\n");
        return 0;

    case IOCTL_ERASE:
        memset(files, 0, sizeof(files));
        printk(KERN_INFO "simplefs: ERASE FS\n");
        return 0;

    case IOCTL_META:
        for (i = 0; i < MAX_FILES; i++)
            if (files[i].used)
                printk(KERN_INFO "META: %s start=%d\n",
                       files[i].name, files[i].start);
        return 0;

    case IOCTL_MAP:
        if (copy_to_user((int __user *)arg, &files[0].start, sizeof(int)))
            return -EFAULT;
        return 0;
    }

    return -EINVAL;
}

/* ================= OPS ================= */
static const struct file_operations fops = {
    .read = fs_read,
    .write = fs_write,
    .unlocked_ioctl = fs_ioctl,
};

/* ================= DIR ================= */
static struct dentry *lookup(struct inode *dir,
                             struct dentry *dentry,
                             unsigned int flags)
{
    struct inode *inode;

    inode = new_inode(dir->i_sb);
    inode->i_mode = S_IFREG | 0666;
    inode->i_fop = &fops;

    d_add(dentry, inode);
    return NULL;
}

static int iterate(struct file *file, struct dir_context *ctx)
{
    int i;

    if (ctx->pos)
        return 0;

    dir_emit_dots(file, ctx);

    for (i = 0; i < MAX_FILES; i++)
        if (files[i].used)
            dir_emit(ctx, files[i].name,
                     strlen(files[i].name),
                     i + 2, DT_REG);

    ctx->pos++;
    return 0;
}

/* ================= DIR OPS ================= */
static const struct inode_operations iops = {
    .lookup = lookup,
};

static const struct file_operations dops = {
    .owner = THIS_MODULE,
    .iterate_shared = iterate,
};

/* ================= SUPERBLOCK ================= */
static int fill(struct super_block *sb, void *data, int silent)
{
    struct inode *root;
    struct buffer_head *bh, *bh2;
    struct simplefs_superblock *s;

    sb->s_magic = MAGIC;

    bh = sb_bread(sb, 0);
    s = (struct simplefs_superblock *)bh->b_data;

    if (s->magic != MAGIC) {
        s->magic = MAGIC;
        s->version = 1;
        s->file_count = 0;
        s->checksum = calc(s);
        mark_buffer_dirty(bh);
    }

    bh2 = sb_bread(sb, SB_BACKUP);
    memcpy(bh2->b_data, s, sizeof(*s));

    root = new_inode(sb);
    root->i_mode = S_IFDIR | 0755;
    root->i_op = &iops;
    root->i_fop = &dops;

    sb->s_root = d_make_root(root);
    return 0;
}

/* ================= MOUNT ================= */
static struct dentry *mount_fs(struct file_system_type *type,
                              int flags,
                              const char *dev,
                              void *data)
{
    return mount_bdev(type, flags, dev, data, fill);
}

/* ================= INIT ================= */
static struct file_system_type fs_type = {
    .owner = THIS_MODULE,
    .name = FS_NAME,
    .mount = mount_fs,
    .kill_sb = kill_block_super,
    .fs_flags = FS_REQUIRES_DEV,
};

static int __init init_fs(void)
{
    return register_filesystem(&fs_type);
}

static void __exit exit_fs(void)
{
    unregister_filesystem(&fs_type);
}

module_init(init_fs);
module_exit(exit_fs);

MODULE_LICENSE("GPL");
