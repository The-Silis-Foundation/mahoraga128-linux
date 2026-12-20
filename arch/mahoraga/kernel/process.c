// SPDX-License-Identifier: GPL-2.0
#include <linux/sched.h>
#include <linux/sched/debug.h>
#include <linux/sched/task.h>
#include <linux/sched/task_stack.h>
#include <linux/string.h>
#include <asm/ptrace.h>
#include <asm/processor.h>

extern void ret_from_fork_kthread(void);
extern void ret_from_fork_user(void);
extern void mahoraga_enter_user(unsigned long entry, unsigned long sp);
unsigned long mahoraga_kernel_sp;
struct task_struct *mahoraga_current;

unsigned long mahoraga_sw_save[14];
struct task_struct *mahoraga_sw_prev;
struct task_struct *mahoraga_sw_next;

void mahoraga_switch_copy(struct task_struct *prev, struct task_struct *next)
{
	int i;

	prev->thread.ra = mahoraga_sw_save[0];
	prev->thread.sp = mahoraga_sw_save[1];
	for (i = 0; i < 12; i++)
		prev->thread.s[i] = mahoraga_sw_save[2 + i];

	mahoraga_sw_save[0] = next->thread.ra;
	mahoraga_sw_save[1] = next->thread.sp;
	for (i = 0; i < 12; i++)
		mahoraga_sw_save[2 + i] = next->thread.s[i];

	mahoraga_sw_prev = prev;
	mahoraga_sw_next = next;
	mahoraga_current = next;
	mahoraga_kernel_sp = (unsigned long)task_pt_regs(next);
}

void mahoraga_kthread_trampoline(unsigned long fn, unsigned long arg)
{
	int (*kfn)(void *) = (int (*)(void *))fn;
	kfn((void *)arg);
	if (current->mm) {
		mahoraga_current = current;
		mahoraga_kernel_sp = (unsigned long)task_pt_regs(current);
		mahoraga_enter_user(current_pt_regs()->epc, current_pt_regs()->sp);
	}
}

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
	memset(&p->thread, 0, sizeof(p->thread));
	if (args->fn) {
		p->thread.ra = (unsigned long)ret_from_fork_kthread;
		p->thread.s[0] = (unsigned long)args->fn;
		p->thread.s[1] = (unsigned long)args->fn_arg;
	} else {
		*childregs = *current_pt_regs();
		if (args->stack)
			childregs->sp = args->stack;
		childregs->a0 = 0;
		childregs->status = 0x20UL;
		p->thread.ra = (unsigned long)ret_from_fork_user;
	}
	p->thread.sp = (unsigned long)childregs;
	return 0;
}

unsigned long __get_wchan(struct task_struct *p)
{
	return 0;
}
