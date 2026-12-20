/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
#ifndef _UAPI__ASM_MAHORAGA_SIGCONTEXT_H
#define _UAPI__ASM_MAHORAGA_SIGCONTEXT_H

#include <asm/ptrace.h>

struct sigcontext {
	struct user_regs_struct sc_regs;
};

#endif /* _UAPI__ASM_MAHORAGA_SIGCONTEXT_H */
