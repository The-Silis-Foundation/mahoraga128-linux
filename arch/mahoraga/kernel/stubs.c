#include <linux/sched/task.h>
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
	struct kernel_clone_args args = {
		.flags		= (lower_32_bits(clone_flags) & ~CSIGNAL),
		.pidfd		= parent_tidptr,
		.child_tid	= child_tidptr,
		.parent_tid	= parent_tidptr,
		.exit_signal	= (lower_32_bits(clone_flags) & CSIGNAL),
		.stack		= newsp,
		.tls		= tls,
	};
	return kernel_clone(&args);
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

/* 128-bit multiply helper emitted by Clang on 64-bit targets.
 * Uses pure 64-bit shift-and-add (zero __int128 ops) so Clang never
 * turns the body into a recursive call to __multi3.
 */
struct u128_ret {
	unsigned long lo;
	unsigned long hi;
};

static struct u128_ret __mul64_to_128(unsigned long a, unsigned long b)
{
	unsigned long rlo = 0, rhi = 0;
	int i;
	for (i = 0; i < 64; i++) {
		if ((b >> i) & 1UL) {
			unsigned long slo = a << i;
			unsigned long shi = i ? (a >> (64 - i)) : 0;
			unsigned long nlo = rlo + slo;
			rhi += shi + (nlo < rlo ? 1UL : 0UL);
			rlo = nlo;
		}
	}
	return (struct u128_ret){ rlo, rhi };
}

__int128 __multi3(__int128 a, __int128 b)
{
	unsigned long al = (unsigned long)(unsigned __int128)a;
	unsigned long ah = (unsigned long)((unsigned __int128)a >> 64);
	unsigned long bl = (unsigned long)(unsigned __int128)b;
	unsigned long bh = (unsigned long)((unsigned __int128)b >> 64);
	struct u128_ret p = __mul64_to_128(al, bl);
	unsigned long hi = p.hi + al * bh + ah * bl;
	return ((__int128)hi << 64) | p.lo;
}
