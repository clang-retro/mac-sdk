#!/bin/sh
# Boot Mac OS 9 in QEMU's mac99 machine with an HFS disk image in the
# second CD-ROM drive for moving files in (fill it with hfsutils: hmount
# xfer.img; hcopy -m App.bin :App; humount). Mac OS 9 does not mount an
# hformat image as a hard disk, since it has no partition map. To put a
# new image in the drive, eject the disk in the Finder, then give the
# monitor command "change cd1 NEW.img raw". Screen on VNC :1; monitor on
# a Unix socket that mon.py drives.
#
#   OS9_DIR=~/os9 sh boot.sh      # needs $OS9_DIR/hd.qcow2 and xfer.img
#
# There is deliberately no usb-tablet: Mac OS 9 has no driver for it, and
# it would take the monitor's mouse events. mon.py selects the USB mouse.
dir=${OS9_DIR:-$HOME/os9}
exec qemu-system-ppc -M mac99,via=pmu -m 512 \
  -drive file="$dir/hd.qcow2",format=qcow2,if=none,id=hd0 \
  -device ide-hd,drive=hd0,bus=ide.0 \
  -drive file="$dir/xfer.img",format=raw,media=cdrom,if=none,id=cd1 \
  -device ide-cd,drive=cd1,bus=ide.1 \
  -boot c -display none -vnc :1 \
  -monitor unix:"$dir/mon.sock",server,nowait \
  -prom-env 'auto-boot?=true'
