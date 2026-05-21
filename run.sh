#!/bin/bash

echo "== CLEAN OLD STATE =="

sudo umount /mnt/simplefs 2>/dev/null
sudo rmmod simplefs 2>/dev/null

echo "== BUILD MODULE =="

make clean
make

echo "== LOAD MODULE =="

sudo insmod simplefs.ko

echo "== MOUNT FS =="

sudo mount -t simplefs /dev/loop12 /mnt/simplefs

echo "== TEST FS =="

cd /mnt/simplefs

echo A > f1
echo B > f2

echo "--- LIST ---"
ls

echo "--- CONTENT ---"
cat f1
cat f2

echo "== DONE =="

