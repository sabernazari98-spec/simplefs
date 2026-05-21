# SimpleFS Kernel Filesystem

## Description
This project is a simple Linux kernel filesystem implemented using VFS.
It supports basic file operations (create, read, write) on a disk-based image.

## Features
- Disk-based filesystem (loop device)
- Mountable via VFS
- File create/read/write
- Directory listing
- Simple superblock with backup
- Basic IOCTL support (reset, metadata, mapping)

## How to Build

```bash
make clean
make
