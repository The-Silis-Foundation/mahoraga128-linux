// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <asm/ptrace.h>

void __init trap_init(void)
{
}

asmlinkage void mahoraga_handle_trap(unsigned long scause,
				     unsigned long sepc,
				     unsigned long stval)
{
	pr_emerg("Mahoraga-64 trap: scause=0x%lx sepc=0x%lx stval=0x%lx\n",
		 scause, sepc, stval);
	for (;;)
		;
}

void show_regs(struct pt_regs *regs)
{
	pr_info("epc=%016lx ra=%016lx sp=%016lx\n",
		regs->epc, regs->ra, regs->sp);
}
