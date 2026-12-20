# SPDX-License-Identifier: GPL-2.0
#
# Makefile for the Mahoraga-64 Linux kernel
#

OBJCOPYFLAGS := -O binary -R .note -R .comment -S
LDFLAGS_vmlinux := -z norelro --no-relax

KBUILD_DEFCONFIG := mahoraga64_nommu_defconfig

KBUILD_AFLAGS += -m64
KBUILD_CFLAGS += -ffreestanding -fno-pic -fno-pie -fno-stack-protector

# Ensure LLVM targets mahoraga64 cleanly
ifeq ($(CONFIG_CC_IS_CLANG),y)
KBUILD_CFLAGS += -fno-asynchronous-unwind-tables -fno-unwind-tables
endif

head-y := arch/mahoraga/kernel/head.o

core-y += arch/mahoraga/kernel/ arch/mahoraga/mm/
libs-y += arch/mahoraga/lib/

archclean:
	$(Q)$(MAKE) $(clean)=arch/mahoraga/kernel

archprepare:
	@:
