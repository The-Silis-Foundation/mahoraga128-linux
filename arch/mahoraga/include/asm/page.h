/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_PAGE_H
#define _ASM_MAHORAGA_PAGE_H

#include <linux/const.h>

#ifndef PAGE_SHIFT
#define PAGE_SHIFT	12
#endif
#ifndef PAGE_SIZE
#define PAGE_SIZE	(_AC(1, UL) << PAGE_SHIFT)
#endif
#ifndef PAGE_MASK
#define PAGE_MASK	(~(PAGE_SIZE - 1))
#endif

#define PAGE_OFFSET	_AC(CONFIG_PAGE_OFFSET, UL)
#define PHYS_OFFSET	_AC(CONFIG_PHYS_OFFSET, UL)

#ifdef CONFIG_MMU
#define __pa(x)		((unsigned long)(x) - PAGE_OFFSET + PHYS_OFFSET)
#define __va(x)		((void *)((unsigned long)(x) - PHYS_OFFSET + PAGE_OFFSET))
#else
#define __pa(x)		((unsigned long)(x))
#define __va(x)		((void *)((unsigned long)(x)))
#endif

#define ARCH_PFN_OFFSET	(PHYS_OFFSET >> PAGE_SHIFT)

#ifndef __ASSEMBLY__
#include <linux/string.h>
typedef struct { unsigned long pte; } pte_t;
typedef struct { unsigned long pmd; } pmd_t;
typedef struct { unsigned long pgd; } pgd_t;
typedef struct { unsigned long pgprot; } pgprot_t;
typedef struct page *pgtable_t;

#define pte_val(x)	((x).pte)
#define pmd_val(x)	((x).pmd)
#define pgd_val(x)	((x).pgd)
#define pgprot_val(x)	((x).pgprot)

#define __pte(x)	((pte_t) { (x) })
#define __pmd(x)	((pmd_t) { (x) })
#define __pgd(x)	((pgd_t) { (x) })
#define __pgprot(x)	((pgprot_t) { (x) })

#define clear_page(page)	memset((page), 0, PAGE_SIZE)
#define copy_page(to, from)	memcpy((to), (from), PAGE_SIZE)
#define clear_user_page(page, vaddr, pg)	clear_page(page)
#define copy_user_page(to, from, vaddr, pg)	copy_page(to, from)

#define virt_addr_valid(vaddr)	((unsigned long)(vaddr) >= PAGE_OFFSET && \
				 (unsigned long)(vaddr) < PAGE_OFFSET + (64UL << 20))
#define virt_to_pfn(kaddr)	(__pa(kaddr) >> PAGE_SHIFT)
#define pfn_to_page(pfn)	(mem_map + ((pfn) - ARCH_PFN_OFFSET))
#define page_to_pfn(page)	((unsigned long)((page) - mem_map) + ARCH_PFN_OFFSET)
#define virt_to_page(kaddr)	pfn_to_page(virt_to_pfn(kaddr))
#define page_to_virt(page)	__va(page_to_pfn(page) << PAGE_SHIFT)
#endif

#include <asm-generic/memory_model.h>
#include <asm-generic/getorder.h>

#endif /* _ASM_MAHORAGA_PAGE_H */
