/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_CURRENT_H
#define _ASM_MAHORAGA_CURRENT_H

#ifndef __ASSEMBLY__
struct task_struct;

/* tp (r4) holds current task_struct * per docs/abi_mahoraga64.md */
static __always_inline struct task_struct *get_current(void)
{
	struct task_struct *cur;
	asm volatile("mov %0, tp" : "=r"(cur));
	return cur;
}

#define current get_current()
#endif

#endif /* _ASM_MAHORAGA_CURRENT_H */
