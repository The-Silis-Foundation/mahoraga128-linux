/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_ATOMIC_H
#define _ASM_MAHORAGA_ATOMIC_H

#include <asm-generic/atomic.h>
#include <linux/irqflags.h>

#ifndef CONFIG_SMP

#define ATOMIC64_INIT(i) { (i) }

#define arch_atomic64_read(v)		READ_ONCE((v)->counter)
#define arch_atomic64_set(v, i)		WRITE_ONCE(((v)->counter), (i))

#define ATOMIC64_OP(op, c_op)						\
static inline void arch_atomic64_##op(s64 i, atomic64_t *v)		\
{									\
	unsigned long flags;						\
	raw_local_irq_save(flags);					\
	v->counter = v->counter c_op i;					\
	raw_local_irq_restore(flags);					\
}

#define ATOMIC64_OP_RETURN(op, c_op)					\
static inline s64 arch_atomic64_##op##_return(s64 i, atomic64_t *v)	\
{									\
	unsigned long flags;						\
	s64 ret;							\
	raw_local_irq_save(flags);					\
	ret = v->counter = v->counter c_op i;				\
	raw_local_irq_restore(flags);					\
	return ret;							\
}

#define ATOMIC64_FETCH_OP(op, c_op)					\
static inline s64 arch_atomic64_fetch_##op(s64 i, atomic64_t *v)	\
{									\
	unsigned long flags;						\
	s64 ret;							\
	raw_local_irq_save(flags);					\
	ret = v->counter;						\
	v->counter = ret c_op i;					\
	raw_local_irq_restore(flags);					\
	return ret;							\
}

#define ATOMIC64_OPS(op, c_op)						\
	ATOMIC64_OP(op, c_op)						\
	ATOMIC64_OP_RETURN(op, c_op)					\
	ATOMIC64_FETCH_OP(op, c_op)

ATOMIC64_OPS(add, +)
ATOMIC64_OPS(sub, -)

#undef ATOMIC64_OPS
#define ATOMIC64_OPS(op, c_op)						\
	ATOMIC64_OP(op, c_op)						\
	ATOMIC64_FETCH_OP(op, c_op)

ATOMIC64_OPS(and, &)
ATOMIC64_OPS(or, |)
ATOMIC64_OPS(xor, ^)

#undef ATOMIC64_OPS
#undef ATOMIC64_FETCH_OP
#undef ATOMIC64_OP_RETURN
#undef ATOMIC64_OP

#define arch_atomic64_add_return	arch_atomic64_add_return
#define arch_atomic64_sub_return	arch_atomic64_sub_return
#define arch_atomic64_fetch_add		arch_atomic64_fetch_add
#define arch_atomic64_fetch_sub		arch_atomic64_fetch_sub
#define arch_atomic64_fetch_and		arch_atomic64_fetch_and
#define arch_atomic64_fetch_or		arch_atomic64_fetch_or
#define arch_atomic64_fetch_xor		arch_atomic64_fetch_xor

#endif /* !CONFIG_SMP */

#endif /* _ASM_MAHORAGA_ATOMIC_H */
