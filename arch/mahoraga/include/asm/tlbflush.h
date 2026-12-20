/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_TLBFLUSH_H
#define _ASM_MAHORAGA_TLBFLUSH_H

#include <linux/mm_types.h>

static inline void local_flush_tlb_all(void)
{
	asm volatile("sfence.vma" ::: "memory");
}

#define flush_tlb_all()				local_flush_tlb_all()
#define flush_tlb_mm(mm)			local_flush_tlb_all()
#define flush_tlb_page(vma, addr)		local_flush_tlb_all()
#define flush_tlb_range(vma, start, end)	local_flush_tlb_all()
#define flush_tlb_kernel_range(start, end)	local_flush_tlb_all()

#endif /* _ASM_MAHORAGA_TLBFLUSH_H */
