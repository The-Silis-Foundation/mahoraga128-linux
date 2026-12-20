/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_IO_H
#define _ASM_MAHORAGA_IO_H

#include <asm/page.h>

#define ioremap(addr, size)		((void __iomem *)__va(addr))
#define ioremap_wc(addr, size)		ioremap(addr, size)
#define ioremap_wt(addr, size)		ioremap(addr, size)
#define ioremap_cache(addr, size)	ioremap(addr, size)
#define iounmap(addr)			do { } while (0)

#include <asm-generic/io.h>

#endif /* _ASM_MAHORAGA_IO_H */
