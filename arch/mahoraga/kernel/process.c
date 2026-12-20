// SPDX-License-Identifier: GPL-2.0
#include <linux/sched.h>
#include <linux/sched/debug.h>
#include <linux/sched/task.h>
#include <linux/sched/task_stack.h>
#include <linux/string.h>
#include <asm/ptrace.h>
#include <asm/processor.h>

void arch_cpu_idle(void)
{
	cpu_relax();
}

void flush_thread(void)
{
}

int copy_thread(struct task_struct *p, const struct kernel_clone_args *args)
{
	struct pt_regs *childregs = task_pt_regs(p);

	memset(childregs, 0, sizeof(*childregs));
	if (args->fn) {
		p->thread.ra = (unsigned long)args->fn;
		p->thread.s[0] = (unsigned long)args->fn_arg;
	} else {
		*childregs = *current_pt_regs();
		if (args->stack)
			childregs->sp = args->stack;
		childregs->a0 = 0;
	}
	p->thread.sp = (unsigned long)childregs;
	return 0;
}

unsigned long __get_wchan(struct task_struct *p)
{
	return 0;
}
