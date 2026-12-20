/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_SYSCALL_H
#define _ASM_MAHORAGA_SYSCALL_H

#include <uapi/linux/audit.h>
#include <linux/sched.h>
#include <asm/ptrace.h>

extern void * const sys_call_table[];

static inline int syscall_get_nr(struct task_struct *task,
				 struct pt_regs *regs)
{
	return regs->a7;
}

static inline void syscall_rollback(struct task_struct *task,
				    struct pt_regs *regs)
{
	regs->a0 = regs->orig_a0;
}

static inline long syscall_get_error(struct task_struct *task,
				     struct pt_regs *regs)
{
	unsigned long error = regs->a0;
	return IS_ERR_VALUE(error) ? error : 0;
}

static inline long syscall_get_return_value(struct task_struct *task,
					    struct pt_regs *regs)
{
	return regs->a0;
}

static inline void syscall_set_return_value(struct task_struct *task,
					    struct pt_regs *regs,
					    int error, long val)
{
	regs->a0 = error ? (unsigned long)error : (unsigned long)val;
}

static inline void syscall_get_arguments(struct task_struct *task,
					 struct pt_regs *regs,
					 unsigned long *args)
{
	args[0] = regs->orig_a0;
	args[1] = regs->a1;
	args[2] = regs->a2;
	args[3] = regs->a3;
	args[4] = regs->a4;
	args[5] = regs->a5;
}

static inline int syscall_get_arch(struct task_struct *task)
{
	return AUDIT_ARCH_RISCV64;
}

#endif /* _ASM_MAHORAGA_SYSCALL_H */
