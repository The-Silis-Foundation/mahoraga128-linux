/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_TLB_H
#define _ASM_MAHORAGA_TLB_H

#include <asm-generic/tlb.h>

#ifdef CONFIG_MMU
#define __pte_free_tlb(tlb, pte, addr)	pte_free((tlb)->mm, pte)
#define __pmd_free_tlb(tlb, pmd, addr)	pmd_free((tlb)->mm, pmd)
#endif

#endif /* _ASM_MAHORAGA_TLB_H */
