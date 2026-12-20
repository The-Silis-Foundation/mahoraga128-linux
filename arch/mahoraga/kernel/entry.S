/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Mahoraga-64 minimal trap/exception entry stub (Phase 5.3A NOMMU).
 */

	.section .text,"ax"
	.globl mahoraga_trap_entry
	.align 3
mahoraga_trap_entry:
	/* Minimal handler: forward to C panic/trap handler */
	csrr a0, 0x53		/* scause */
	csrr a1, 0x52		/* sepc */
	csrr a2, 0x54		/* stval */
	call mahoraga_handle_trap
	sret
