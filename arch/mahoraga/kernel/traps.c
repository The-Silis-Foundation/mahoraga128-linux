// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <linux/syscalls.h>
#include <linux/unistd.h>
#include <asm/ptrace.h>
#include <asm/csr.h>

struct pt_regs mahoraga_trap_regs;

extern void mahoraga_timer_irq(void);
extern void do_page_fault(struct pt_regs *regs);
extern void * const sys_call_table[];

typedef asmlinkage long (*syscall_fn_t)(unsigned long, unsigned long,
					unsigned long, unsigned long,
					unsigned long, unsigned long);

void __init trap_init(void)
{
}

asmlinkage void mahoraga_dispatch_trap(struct pt_regs *regs)
{
	struct pt_regs saved;
	int from_user = ((regs->status & 0x100UL) == 0);
	unsigned long scause = regs->cause;

	if (from_user) {
		saved = *regs;
		regs = &saved;
		*current_pt_regs() = saved;
	}

	/* Supervisor timer interrupt: bit 63 set, cause 5 */
	if (scause == ((1UL << 63) | 5UL)) {
		mahoraga_timer_irq();
		if (from_user)
			mahoraga_trap_regs = saved;
		return;
	}

#ifdef CONFIG_MMU
	/* Sv39 page faults: 12=insn, 13=load, 15=store/AMO */
	if (scause == 12UL || scause == 13UL || scause == 15UL) {
		do_page_fault(regs);
		if (from_user)
			mahoraga_trap_regs = saved;
		return;
	}
#endif

	/* ECALL from U-mode (8) or S-mode (9) */
	if (scause == 8UL || scause == 9UL) {
		unsigned long nr = regs->a7;
		syscall_fn_t fn;

		regs->epc += 8;
		if (nr < __NR_syscalls) {
			fn = (syscall_fn_t)sys_call_table[nr];
			regs->a0 = fn(regs->orig_a0, regs->a1, regs->a2,
				      regs->a3, regs->a4, regs->a5);
		} else {
			regs->a0 = -ENOSYS;
		}
		if (from_user)
			mahoraga_trap_regs = saved;
		return;
	}

	pr_emerg("Mahoraga-64 trap: scause=0x%lx sepc=0x%lx stval=0x%lx\n",
		 scause, regs->epc, regs->badaddr);
	for (;;)
		;
}

void show_regs(struct pt_regs *regs)
{
	pr_info("epc=%016lx ra=%016lx sp=%016lx\n",
		regs->epc, regs->ra, regs->sp);
}

asmlinkage void mahoraga_fork_copy_regs(struct pt_regs *regs)
{
	mahoraga_trap_regs = *regs;
}
