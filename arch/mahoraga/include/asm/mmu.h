/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_MMU_H
#define _ASM_MAHORAGA_MMU_H

typedef struct {
	unsigned long end_brk;
} mm_context_t;

#define arch_vma_access_permitted(vma, write, execute, foreign) (true)

#endif /* _ASM_MAHORAGA_MMU_H */
