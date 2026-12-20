/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_PGTABLE_H
#define _ASM_MAHORAGA_PGTABLE_H

#include <asm/page.h>

#ifdef CONFIG_MMU
/* Sv39 3-level paging: PGD (VPN2) -> PMD (VPN1) -> PTE (VPN0) */
#define PGDIR_SHIFT	30
#define PMD_SHIFT	21
#define PGDIR_SIZE	(_AC(1, UL) << PGDIR_SHIFT)
#define PGDIR_MASK	(~(PGDIR_SIZE - 1))
#define PMD_SIZE	(_AC(1, UL) << PMD_SHIFT)
#define PMD_MASK	(~(PMD_SIZE - 1))

#define PTRS_PER_PGD	512
#define PTRS_PER_PMD	512
#define PTRS_PER_PTE	512

#define USER_PTRS_PER_PGD	(TASK_SIZE / PGDIR_SIZE)
#define FIRST_USER_ADDRESS	0UL

#define VMALLOC_START	(PAGE_OFFSET + (64UL << 20))
#define VMALLOC_END	(PAGE_OFFSET + (512UL << 20))

/* Sv39 PTE flags (RISC-V Privileged Spec 4.4.1 / docs/mmu_sv39.md) */
#define _PAGE_PRESENT	(1UL << 0)	/* V */
#define _PAGE_READ	(1UL << 1)	/* R */
#define _PAGE_WRITE	(1UL << 2)	/* W */
#define _PAGE_EXEC	(1UL << 3)	/* X */
#define _PAGE_USER	(1UL << 4)	/* U */
#define _PAGE_GLOBAL	(1UL << 5)	/* G */
#define _PAGE_ACCESSED	(1UL << 6)	/* A */
#define _PAGE_DIRTY	(1UL << 7)	/* D */
#define _PAGE_SOFT	(1UL << 8)	/* RSW */
#define _PAGE_PFN_SHIFT	10
#define PFN_PTE_SHIFT	_PAGE_PFN_SHIFT

#define _PAGE_BASE	(_PAGE_PRESENT | _PAGE_ACCESSED | _PAGE_DIRTY)
#define _PAGE_KERNEL	(_PAGE_BASE | _PAGE_READ | _PAGE_WRITE | _PAGE_EXEC | _PAGE_GLOBAL)
#define _PAGE_PROT_NONE	_PAGE_PRESENT

#define PAGE_NONE	__pgprot(_PAGE_PROT_NONE)
#define PAGE_READ	__pgprot(_PAGE_BASE | _PAGE_USER | _PAGE_READ)
#define PAGE_WRITE	__pgprot(_PAGE_BASE | _PAGE_USER | _PAGE_READ | _PAGE_WRITE)
#define PAGE_EXEC	__pgprot(_PAGE_BASE | _PAGE_USER | _PAGE_EXEC)
#define PAGE_READ_EXEC	__pgprot(_PAGE_BASE | _PAGE_USER | _PAGE_READ | _PAGE_EXEC)
#define PAGE_WRITE_EXEC	__pgprot(_PAGE_BASE | _PAGE_USER | _PAGE_READ | _PAGE_WRITE | _PAGE_EXEC)
#define PAGE_SHARED	PAGE_WRITE
#define PAGE_COPY	PAGE_READ
#define PAGE_COPY_EXEC	PAGE_READ_EXEC
#define PAGE_KERNEL	__pgprot(_PAGE_KERNEL)

#define pgprot_noncached(prot)		(prot)
#define pgprot_writecombine(prot)	(prot)
#define kern_addr_valid(addr)		(1)

#include <asm-generic/pgtable-nopud.h>

#ifndef __ASSEMBLY__
struct page;
struct mm_struct;

extern pgd_t swapper_pg_dir[PTRS_PER_PGD];

#define pte_ERROR(e)	pr_err("%s:%d: bad pte %016lx.\n", __FILE__, __LINE__, pte_val(e))
#define pmd_ERROR(e)	pr_err("%s:%d: bad pmd %016lx.\n", __FILE__, __LINE__, pmd_val(e))
#define pgd_ERROR(e)	pr_err("%s:%d: bad pgd %016lx.\n", __FILE__, __LINE__, pgd_val(e))

static inline int pte_none(pte_t pte)		{ return !pte_val(pte); }
static inline int pte_present(pte_t pte)	{ return (pte_val(pte) & _PAGE_PRESENT) != 0; }
static inline int pte_write(pte_t pte)		{ return (pte_val(pte) & _PAGE_WRITE) != 0; }
static inline int pte_exec(pte_t pte)		{ return (pte_val(pte) & _PAGE_EXEC) != 0; }
static inline int pte_dirty(pte_t pte)		{ return (pte_val(pte) & _PAGE_DIRTY) != 0; }
static inline int pte_young(pte_t pte)		{ return (pte_val(pte) & _PAGE_ACCESSED) != 0; }
static inline unsigned long pte_pfn(pte_t pte)	{ return pte_val(pte) >> _PAGE_PFN_SHIFT; }

static inline pte_t pfn_pte(unsigned long pfn, pgprot_t prot)
{
	return __pte((pfn << _PAGE_PFN_SHIFT) | pgprot_val(prot));
}

static inline pte_t pte_mkwrite_novma(pte_t pte) { return __pte(pte_val(pte) | _PAGE_WRITE); }
static inline pte_t pte_wrprotect(pte_t pte)	{ return __pte(pte_val(pte) & ~_PAGE_WRITE); }
static inline pte_t pte_mkclean(pte_t pte)	{ return __pte(pte_val(pte) & ~_PAGE_DIRTY); }
static inline pte_t pte_mkdirty(pte_t pte)	{ return __pte(pte_val(pte) | _PAGE_DIRTY); }
static inline pte_t pte_mkold(pte_t pte)	{ return __pte(pte_val(pte) & ~_PAGE_ACCESSED); }
static inline pte_t pte_mkyoung(pte_t pte)	{ return __pte(pte_val(pte) | _PAGE_ACCESSED); }
static inline pte_t pte_modify(pte_t pte, pgprot_t newprot)
{
	return __pte((pte_val(pte) & ((~0UL << _PAGE_PFN_SHIFT) | _PAGE_SOFT)) |
		     (pgprot_val(newprot) & ~_PAGE_SOFT));
}

#define pte_page(x)		pfn_to_page(pte_pfn(x))
#define pte_clear(mm, addr, ptep) set_pte(ptep, __pte(0))
static inline void set_pte(pte_t *ptep, pte_t pteval) { *ptep = pteval; }

static inline int pmd_none(pmd_t pmd)		{ return !pmd_val(pmd); }
static inline int pmd_present(pmd_t pmd)	{ return (pmd_val(pmd) & _PAGE_PRESENT) != 0; }
static inline int pmd_bad(pmd_t pmd)		{ return (pmd_val(pmd) & (_PAGE_READ | _PAGE_WRITE | _PAGE_EXEC)) != 0; }
static inline void pmd_clear(pmd_t *pmdp)	{ *pmdp = __pmd(0); }
static inline unsigned long pmd_page_vaddr(pmd_t pmd)
{
	return (unsigned long)__va((pmd_val(pmd) >> _PAGE_PFN_SHIFT) << PAGE_SHIFT);
}
static inline unsigned long pmd_pfn(pmd_t pmd)
{
	return pmd_val(pmd) >> _PAGE_PFN_SHIFT;
}
static inline struct page *pmd_page(pmd_t pmd)
{
	return pfn_to_page(pmd_pfn(pmd));
}
static inline void set_pmd(pmd_t *pmdp, pmd_t pmdval) { *pmdp = pmdval; }

static inline int pud_none(pud_t pud)		{ return !pud_val(pud); }
static inline int pud_present(pud_t pud)	{ return (pud_val(pud) & _PAGE_PRESENT) != 0; }
static inline int pud_bad(pud_t pud)		{ return (pud_val(pud) & (_PAGE_READ | _PAGE_WRITE | _PAGE_EXEC)) != 0; }
static inline void pud_clear(pud_t *pudp)	{ *pudp = __pud(0); }
static inline struct page *pud_page(pud_t pud)
{
	return pfn_to_page(pud_val(pud) >> _PAGE_PFN_SHIFT);
}
static inline pmd_t *pud_pgtable(pud_t pud)
{
	return (pmd_t *)__va((pud_val(pud) >> _PAGE_PFN_SHIFT) << PAGE_SHIFT);
}
static inline void set_pud(pud_t *pudp, pud_t pudval) { *pudp = pudval; }

#define pmd_index(addr)		(((addr) >> PMD_SHIFT) & (PTRS_PER_PMD - 1))
#define pgd_index(addr)		(((addr) >> PGDIR_SHIFT) & (PTRS_PER_PGD - 1))
#define pgd_offset(mm, addr)	((mm)->pgd + pgd_index(addr))
#define pmd_offset(pud, addr)	(pud_pgtable(*(pud)) + pmd_index(addr))
#define pte_offset_kernel(pmd, addr) \
	((pte_t *)pmd_page_vaddr(*(pmd)) + (((addr) >> PAGE_SHIFT) & (PTRS_PER_PTE - 1)))

#define pfn_pmd(pfn, prot)	__pmd(((pfn) << _PAGE_PFN_SHIFT) | pgprot_val(prot))
#define pfn_pud(pfn, prot)	__pud(((pfn) << _PAGE_PFN_SHIFT) | pgprot_val(prot))
#define pte_pgprot(pte)		__pgprot(pte_val(pte) & ((1UL << _PAGE_PFN_SHIFT) - 1))

#define update_mmu_cache(vma, addr, ptep)		do { } while (0)
#define update_mmu_cache_range(vmf, vma, addr, ptep, nr) do { } while (0)

#define __pte_to_swp_entry(pte)	((swp_entry_t) { pte_val(pte) })
#define __swp_entry_to_pte(x)	((pte_t) { (x).val })
#define __swp_type(x)		(0)
#define __swp_offset(x)		(0)
#define __swp_entry(type, off)	((swp_entry_t) { 0 })
static inline int pte_swp_exclusive(pte_t pte) { return 0; }
static inline pte_t pte_swp_mkexclusive(pte_t pte) { return pte; }
static inline pte_t pte_swp_clear_exclusive(pte_t pte) { return pte; }
#endif /* !__ASSEMBLY__ */

#else /* !CONFIG_MMU */

#include <asm-generic/pgtable-nopmd.h>
#define pgprot_noncached(prot)		(prot)
#define pgprot_writecombine(prot)	(prot)
#define PAGE_KERNEL			__pgprot(0)
#define kern_addr_valid(addr)		(1)
#define VMALLOC_START			0
#define VMALLOC_END			(~0UL)
extern pgd_t swapper_pg_dir[];
#define pte_present(pte)		(0)
#define pte_none(pte)			(1)
#define pte_pfn(pte)			(0)
#define set_pte(ptep, pteval)		(*(ptep) = (pteval))
#define pgd_index(addr)			(0)
#define pgd_offset(mm, addr)		((pgd_t *)0)
#ifndef __ASSEMBLY__
static inline int pte_write(pte_t pte) { return 0; }
static inline int pte_dirty(pte_t pte) { return 0; }
static inline int pte_young(pte_t pte) { return 0; }
#endif

#endif /* CONFIG_MMU */

#endif /* _ASM_MAHORAGA_PGTABLE_H */
