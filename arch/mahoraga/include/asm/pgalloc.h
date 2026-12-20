/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_PGALLOC_H
#define _ASM_MAHORAGA_PGALLOC_H

#include <linux/mm.h>
#include <asm/page.h>

#ifdef CONFIG_MMU
#include <asm-generic/pgalloc.h>

static inline void pmd_populate_kernel(struct mm_struct *mm, pmd_t *pmd,
				       pte_t *pte)
{
	set_pmd(pmd, pfn_pmd(__pa(pte) >> PAGE_SHIFT, __pgprot(_PAGE_PRESENT)));
}

static inline void pmd_populate(struct mm_struct *mm, pmd_t *pmd,
				pgtable_t pte)
{
	set_pmd(pmd, pfn_pmd(page_to_pfn(pte), __pgprot(_PAGE_PRESENT)));
}

static inline void pud_populate(struct mm_struct *mm, pud_t *pud, pmd_t *pmd)
{
	set_pud(pud, pfn_pud(__pa(pmd) >> PAGE_SHIFT, __pgprot(_PAGE_PRESENT)));
}

static inline pgd_t *pgd_alloc(struct mm_struct *mm)
{
	pgd_t *pgd = (pgd_t *)__get_free_page(GFP_KERNEL);
	if (pgd) {
		memset(pgd, 0, USER_PTRS_PER_PGD * sizeof(pgd_t));
		memcpy(pgd + USER_PTRS_PER_PGD,
		       swapper_pg_dir + USER_PTRS_PER_PGD,
		       (PTRS_PER_PGD - USER_PTRS_PER_PGD) * sizeof(pgd_t));
	}
	return pgd;
}
#endif

#endif /* _ASM_MAHORAGA_PGALLOC_H */
