/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_BARRIER_H
#define _ASM_MAHORAGA_BARRIER_H

#ifndef __ASSEMBLY__
#define mb()		asm volatile("" ::: "memory")
#define rmb()		mb()
#define wmb()		mb()
#define dma_rmb()	mb()
#define dma_wmb()	mb()
#endif

#include <asm-generic/barrier.h>

#endif /* _ASM_MAHORAGA_BARRIER_H */
