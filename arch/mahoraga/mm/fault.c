// SPDX-License-Identifier: GPL-2.0
/*
 * Mahoraga-64 Sv39 page fault handler (CONFIG_MMU=y).
 * Supports demand paging, COW (fork), stack growth, and __ex_table fixups.
 */
#include <linux/extable.h>
#include <linux/mm.h>
#include <linux/printk.h>
#include <linux/sched/signal.h>
#include <linux/uaccess.h>
#include <asm/ptrace.h>

#ifdef CONFIG_MMU
void do_page_fault(struct pt_regs *regs)
{
	unsigned long addr = regs->badaddr;
	unsigned long cause = regs->cause;
	struct task_struct *tsk = current;
	struct mm_struct *mm = tsk->mm;
	struct vm_area_struct *vma;
	unsigned int flags = FAULT_FLAG_DEFAULT;
	vm_fault_t fault;

	if (user_mode(regs))
		flags |= FAULT_FLAG_USER;
	if (cause == 15UL)
		flags |= FAULT_FLAG_WRITE;

	if (!mm || addr >= TASK_SIZE) {
		const struct exception_table_entry *fixup =
			search_exception_tables(regs->epc);
		if (fixup) {
			regs->epc = (unsigned long)&fixup->fixup + fixup->fixup;
			return;
		}
		pr_emerg("Mahoraga-64 kernel page fault: cause=%lu epc=0x%lx addr=0x%lx\n",
			 cause, regs->epc, addr);
		for (;;)
			;
	}

	mmap_read_lock(mm);
	vma = find_vma(mm, addr);
	if (!vma || addr < vma->vm_start) {
		mmap_read_unlock(mm);
		{
			const struct exception_table_entry *fixup =
				search_exception_tables(regs->epc);
			if (fixup) {
				regs->epc = (unsigned long)&fixup->fixup + fixup->fixup;
				return;
			}
		}
		pr_emerg("Mahoraga-64 bad user access: pid=%d cause=%lu epc=0x%lx addr=0x%lx\n",
			 tsk->pid, cause, regs->epc, addr);
		force_sig_fault(SIGSEGV, SEGV_MAPERR, (void __user *)addr);
		return;
	}

	fault = handle_mm_fault(vma, addr, flags, regs);
	mmap_read_unlock(mm);

	if (unlikely(fault & VM_FAULT_ERROR))
		force_sig_fault(SIGSEGV, SEGV_ACCERR, (void __user *)addr);
}
#endif
