/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_PROCESSOR_H
#define _ASM_MAHORAGA_PROCESSOR_H

#include <asm/ptrace.h>

#define TASK_SIZE	(~0UL)
#define STACK_TOP	TASK_SIZE
#define STACK_TOP_MAX	TASK_SIZE

struct thread_struct {
	unsigned long ra;
	unsigned long sp;
	unsigned long s[12];
};

#define INIT_THREAD  { }

#define KSTK_EIP(tsk)	(0)
#define KSTK_ESP(tsk)	(0)

#define start_thread(regs, new_pc, new_sp) do { \
	(regs)->epc = (new_pc); \
	(regs)->sp  = (new_sp); \
} while (0)

#define task_pt_regs(task) \
	((struct pt_regs *)(task_stack_page(task) + THREAD_SIZE) - 1)
#define current_pt_regs()	task_pt_regs(current)

#define cpu_relax()	barrier()

extern unsigned long __get_wchan(struct task_struct *p);

#endif /* _ASM_MAHORAGA_PROCESSOR_H */
