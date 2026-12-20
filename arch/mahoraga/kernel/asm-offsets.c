// SPDX-License-Identifier: GPL-2.0
#include <linux/kbuild.h>
#include <asm/ptrace.h>
#include <asm/thread_info.h>

int main(void)
{
	DEFINE(PT_SIZE, sizeof(struct pt_regs));
	OFFSET(PT_EPC, pt_regs, epc);
	OFFSET(PT_RA, pt_regs, ra);
	OFFSET(PT_SP, pt_regs, sp);
	OFFSET(PT_SSTATUS, pt_regs, status);
	OFFSET(PT_SCAUSE, pt_regs, cause);
	OFFSET(PT_STVAL, pt_regs, badaddr);
	OFFSET(PT_ORIG_A0, pt_regs, orig_a0);
	OFFSET(TI_FLAGS, thread_info, flags);
	OFFSET(TI_PREEMPT, thread_info, preempt_count);
	return 0;
}
