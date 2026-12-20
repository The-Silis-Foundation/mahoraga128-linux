/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_PTRACE_H
#define _ASM_MAHORAGA_PTRACE_H

#include <uapi/asm/ptrace.h>
#include <asm/csr.h>

#ifndef __ASSEMBLY__
/*
 * Matches docs/abi_mahoraga64.md Section 2.4:
 * sizeof(struct pt_regs) == 304 bytes (0x130), 16-byte aligned.
 */
struct pt_regs {
	unsigned long epc;
	unsigned long ra;
	unsigned long sp;
	unsigned long gp;
	unsigned long tp;
	unsigned long t0;
	unsigned long t1;
	unsigned long t2;
	unsigned long s0;
	unsigned long s1;
	unsigned long a0;
	unsigned long a1;
	unsigned long a2;
	unsigned long a3;
	unsigned long a4;
	unsigned long a5;
	unsigned long a6;
	unsigned long a7;
	unsigned long s2;
	unsigned long s3;
	unsigned long s4;
	unsigned long s5;
	unsigned long s6;
	unsigned long s7;
	unsigned long s8;
	unsigned long s9;
	unsigned long s10;
	unsigned long s11;
	unsigned long t3;
	unsigned long t4;
	unsigned long t5;
	unsigned long t6;
	unsigned long status;
	unsigned long badaddr;
	unsigned long cause;
	unsigned long flags;
	unsigned long orig_a0;
	unsigned long reserved;
};

#define user_mode(regs)		(((regs)->status & SSTATUS_SPP) == 0)
#define instruction_pointer(regs) ((regs)->epc)
#define profile_pc(regs)	instruction_pointer(regs)
#define regs_return_value(regs)	((regs)->a0)

static inline unsigned long user_stack_pointer(struct pt_regs *regs)
{
	return regs->sp;
}

static inline void instruction_pointer_set(struct pt_regs *regs,
					   unsigned long val)
{
	regs->epc = val;
}
#endif

#endif /* _ASM_MAHORAGA_PTRACE_H */
