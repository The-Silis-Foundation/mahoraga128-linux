# SPDX-License-Identifier: GPL-2.0
#
# Makefile for the Mahoraga-64 Linux kernel core.
#

extra-y := vmlinux.lds

obj-y := head.o entry.o setup.o traps.o irq.o time.o process.o syscall_table.o stubs.o
obj-$(CONFIG_BINFMT_FLAT) += binfmt_mahoraga.o
