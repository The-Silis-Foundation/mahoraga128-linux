// SPDX-License-Identifier: GPL-2.0
/*
 * Mahoraga-64 Sv39 page fault handler (CONFIG_MMU=y).
 * Supports demand paging, COW (fork), automatic VM_GROWSDOWN stack growth,
 * and __ex_table fixups.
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
		if (addr >= VMALLOC_START && addr < VMALLOC_END && mm) {
			unsigned int idx = pgd_index(addr);
			pgd_t *pgd = mm->pgd + idx;
			pgd_t *pgd_k = swapper_pg_dir + idx;
			if (!pgd_present(*pgd) && pgd_present(*pgd_k)) {
				set_pgd(pgd, *pgd_k);
				return;
			}
		}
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
	if (vma && addr < vma->vm_start) {
		if (vma->vm_flags & VM_GROWSDOWN) {
			mmap_read_unlock(mm);
			if (mmap_write_lock_killable(mm))
				return;
			vma = find_vma(mm, addr);
			if (vma && (vma->vm_flags & VM_GROWSDOWN) &&
			    expand_stack_locked(vma, addr) == 0) {
				mmap_write_downgrade(mm);
			} else {
				mmap_write_unlock(mm);
				vma = NULL;
			}
		} else {
			vma = NULL;
			mmap_read_unlock(mm);
		}
	} else if (!vma) {
		mmap_read_unlock(mm);
	}

	if (unlikely(!vma)) {
		const struct exception_table_entry *fixup =
			search_exception_tables(regs->epc);
		if (fixup) {
			regs->epc = (unsigned long)&fixup->fixup + fixup->fixup;
			return;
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
