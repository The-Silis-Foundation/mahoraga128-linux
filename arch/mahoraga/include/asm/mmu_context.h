/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_MMU_CONTEXT_H
#define _ASM_MAHORAGA_MMU_CONTEXT_H

#ifdef CONFIG_MMU
#include <linux/mm_types.h>
#include <asm/csr.h>
#include <asm/page.h>
#include <asm/tlbflush.h>

static inline void switch_mm(struct mm_struct *prev, struct mm_struct *next,
			     struct task_struct *task)
{
	unsigned long satp_val;

	if (prev == next)
		return;
	satp_val = SATP_MODE_SV39 | ((__pa(next->pgd) >> PAGE_SHIFT) & SATP_PPN_MASK);
	csr_write(CSR_SATP, satp_val);
	local_flush_tlb_all();
}

static inline int arch_dup_mmap(struct mm_struct *oldmm, struct mm_struct *mm)
{
	return 0;
}
static inline void arch_exit_mmap(struct mm_struct *mm)
{
}

#include <asm-generic/mmu_context.h>
#else
#include <asm-generic/nommu_context.h>
#endif

#endif /* _ASM_MAHORAGA_MMU_CONTEXT_H */
