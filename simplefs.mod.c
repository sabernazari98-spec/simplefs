#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/elfnote-lto.h>
#include <linux/export-internal.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

#ifdef CONFIG_UNWINDER_ORC
#include <asm/orc_header.h>
ORC_HEADER;
#endif

BUILD_SALT;
BUILD_LTO_INFO;

MODULE_INFO(vermagic, VERMAGIC_STRING);
MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};

#ifdef CONFIG_MITIGATION_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x87a21cb3, "__ubsan_handle_out_of_bounds" },
	{ 0xb5b7083c, "unregister_filesystem" },
	{ 0x52c864b0, "__bread_gfp" },
	{ 0x69dd3b5b, "crc32_le" },
	{ 0x81f930bc, "mark_buffer_dirty" },
	{ 0x5390c505, "d_make_root" },
	{ 0x4c03a563, "random_kmalloc_seed" },
	{ 0x1004e946, "kmalloc_caches" },
	{ 0xbf55f104, "kmalloc_trace" },
	{ 0x88db9f48, "__check_object_size" },
	{ 0x13c49cc2, "_copy_from_user" },
	{ 0xe2d5255a, "strcmp" },
	{ 0x9166fada, "strncpy" },
	{ 0xb7fd1660, "sync_dirty_buffer" },
	{ 0x7198e5e1, "__brelse" },
	{ 0x37a0cba, "kfree" },
	{ 0x65487097, "__x86_indirect_thunk_rax" },
	{ 0xba8fbd64, "_raw_spin_lock" },
	{ 0xb5b54b34, "_raw_spin_unlock" },
	{ 0x1a79c8e9, "__x86_indirect_thunk_r13" },
	{ 0xa916b694, "strnlen" },
	{ 0xcbd4898c, "fortify_panic" },
	{ 0x619cb7dd, "simple_read_from_buffer" },
	{ 0x957464ee, "kill_block_super" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0xb11ea0d7, "register_filesystem" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0x8de34f61, "mount_bdev" },
	{ 0x6e98a9a5, "new_inode" },
	{ 0x1c9c565a, "d_add" },
	{ 0x122c3a7e, "_printk" },
	{ 0x6b10bee1, "_copy_to_user" },
	{ 0x73776b79, "module_layout" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "15B1800112218CA76CBC1A4");
