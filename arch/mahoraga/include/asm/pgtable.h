/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_PGTABLE_H
#define _ASM_MAHORAGA_PGTABLE_H

#include <asm-generic/pgtable-nopmd.h>
#include <asm/page.h>

#define pgprot_noncached(prot)	(prot)
#define pgprot_writecombine(prot) (prot)
#define PAGE_KERNEL		__pgprot(0)
#define kern_addr_valid(addr)	(1)
#define VMALLOC_START		0
#define VMALLOC_END		(~0UL)
extern pgd_t swapper_pg_dir[];
#define pte_present(pte)	(0)
#define pte_none(pte)		(1)
#define pte_pfn(pte)		(0)
#define set_pte(ptep, pteval)	(*(ptep) = (pteval))

#define pgd_index(addr)		(0)
#define pgd_offset(mm, addr)	((pgd_t *)0)

#ifndef __ASSEMBLY__
static inline int pte_write(pte_t pte) { return 0; }
static inline int pte_dirty(pte_t pte) { return 0; }
static inline int pte_young(pte_t pte) { return 0; }
#endif

#endif /* _ASM_MAHORAGA_PGTABLE_H */
