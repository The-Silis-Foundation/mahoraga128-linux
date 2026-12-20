/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_FIXMAP_H
#define _ASM_MAHORAGA_FIXMAP_H

#include <linux/pgtable.h>
#include <asm/page.h>

#ifdef CONFIG_MMU
#define FIXADDR_TOP	(VMALLOC_START - PAGE_SIZE)
#define NR_FIX_BTMAPS	64
#define FIX_BTMAPS_SLOTS 4
#define TOTAL_FIX_BTMAPS (NR_FIX_BTMAPS * FIX_BTMAPS_SLOTS)

enum fixed_addresses {
	FIX_HOLE,
	FIX_BTMAP_END = FIX_HOLE + 1,
	FIX_BTMAP_BEGIN = FIX_BTMAP_END + TOTAL_FIX_BTMAPS - 1,
	__end_of_fixed_addresses
};

#define FIXADDR_SIZE	(__end_of_fixed_addresses << PAGE_SHIFT)
#define FIXADDR_START	(FIXADDR_TOP - FIXADDR_SIZE)

#define FIXMAP_PAGE_NORMAL	PAGE_KERNEL
#define FIXMAP_PAGE_NOCACHE	PAGE_KERNEL
#define FIXMAP_PAGE_IO		PAGE_KERNEL
#define FIXMAP_PAGE_CLEAR	__pgprot(0)

#include <asm-generic/fixmap.h>

static inline void __early_set_fixmap(enum fixed_addresses idx,
				      phys_addr_t phys, pgprot_t flags)
{
}
#endif

#endif /* _ASM_MAHORAGA_FIXMAP_H */
