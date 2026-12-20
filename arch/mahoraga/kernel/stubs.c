// SPDX-License-Identifier: GPL-2.0
/*
 * Mahoraga-64 bring-up stubs for Phase 5.3A NOMMU vmlinux.
 */
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/ptrace.h>
#include <linux/sched.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/delay.h>
#include <linux/dma-map-ops.h>
#include <linux/memblock.h>

void machine_restart(char *cmd)
{
	volatile unsigned int *syscon =
		(volatile unsigned int *)CONFIG_MAHORAGA_SYSCON_BASE;
	*syscon = 0x7777;
	for (;;)
		;
}

void machine_halt(void)
{
	volatile unsigned int *syscon =
		(volatile unsigned int *)CONFIG_MAHORAGA_SYSCON_BASE;
	*syscon = 0x5555;
	for (;;)
		;
}

void machine_power_off(void)
{
	volatile unsigned int *syscon =
		(volatile unsigned int *)CONFIG_MAHORAGA_SYSCON_BASE;
	*syscon = 0x5555;
	for (;;)
		;
}

void __delay(unsigned long cycles)
{
	while (cycles--)
		cpu_relax();
}

void __const_udelay(unsigned long xloops)
{
	__delay(xloops >> 16);
}

int is_valid_bugaddr(unsigned long addr)
{
	return 0;
}

void show_stack(struct task_struct *task, unsigned long *sp, const char *loglvl)
{
}

void ptrace_disable(struct task_struct *child)
{
}

long arch_ptrace(struct task_struct *child, long request,
		 unsigned long addr, unsigned long data)
{
	return -EIO;
}

struct task_struct *__switch_to(struct task_struct *prev,
				struct task_struct *next)
{
	return prev;
}

void arch_sync_dma_for_cpu(phys_addr_t paddr, size_t size,
			   enum dma_data_direction dir)
{
}

void arch_sync_dma_for_device(phys_addr_t paddr, size_t size,
			      enum dma_data_direction dir)
{
}

void __init arch_zone_limits_init(unsigned long *max_zone_pfn)
{
	max_zone_pfn[ZONE_NORMAL] = PFN_DOWN(memblock_end_of_DRAM());
}

asmlinkage long sys_clone(unsigned long clone_flags, unsigned long newsp,
			  int __user *parent_tidptr, unsigned long tls,
			  int __user *child_tidptr)
{
	return -ENOSYS;
}

asmlinkage long sys_newfstat(unsigned int fd, void __user *statbuf)
{
	return -ENOSYS;
}

asmlinkage long sys_newfstatat(int dfd, const char __user *filename,
			       void __user *statbuf, int flag)
{
	return -ENOSYS;
}

/* 128-bit multiply helper emitted by Clang on 64-bit targets */
__int128 __multi3(__int128 a, __int128 b)
{
	unsigned long al = (unsigned long)(unsigned __int128)a;
	unsigned long ah = (unsigned long)((unsigned __int128)a >> 64);
	unsigned long bl = (unsigned long)(unsigned __int128)b;
	unsigned long bh = (unsigned long)((unsigned __int128)b >> 64);
	unsigned long lo = al * bl;
	/* 32x32->64 partial products for high 64 bits */
	unsigned long a0 = al & 0xFFFFFFFFUL, a1 = al >> 32;
	unsigned long b0 = bl & 0xFFFFFFFFUL, b1 = bl >> 32;
	unsigned long p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
	unsigned long mid = (p00 >> 32) + (p01 & 0xFFFFFFFFUL) + (p10 & 0xFFFFFFFFUL);
	unsigned long hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32);
	hi += al * bh + ah * bl;
	return ((__int128)hi << 64) | lo;
}
