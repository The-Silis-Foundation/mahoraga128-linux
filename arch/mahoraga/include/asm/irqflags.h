/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_IRQFLAGS_H
#define _ASM_MAHORAGA_IRQFLAGS_H

#include <asm/csr.h>

static inline unsigned long arch_local_save_flags(void)
{
	return csr_read(CSR_SSTATUS);
}

static inline void arch_local_irq_restore(unsigned long flags)
{
	csr_write(CSR_SSTATUS, flags);
}

static inline unsigned long arch_local_irq_save(void)
{
	unsigned long flags = csr_read(CSR_SSTATUS);
	csr_write(CSR_SSTATUS, flags & ~SSTATUS_SIE);
	return flags;
}

static inline void arch_local_irq_enable(void)
{
	csr_write(CSR_SSTATUS, csr_read(CSR_SSTATUS) | SSTATUS_SIE);
}

static inline void arch_local_irq_disable(void)
{
	csr_write(CSR_SSTATUS, csr_read(CSR_SSTATUS) & ~SSTATUS_SIE);
}

static inline int arch_irqs_disabled_flags(unsigned long flags)
{
	return !(flags & SSTATUS_SIE);
}

static inline int arch_irqs_disabled(void)
{
	return arch_irqs_disabled_flags(arch_local_save_flags());
}

#endif /* _ASM_MAHORAGA_IRQFLAGS_H */
