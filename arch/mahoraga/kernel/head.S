/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Mahoraga-64 kernel entry point (CONFIG_MMU=n).
 * Links at CONFIG_PHYS_OFFSET (0x00100000 for NOMMU).
 */

	.section .head.text,"ax"
	.globl _start
_start:
	/* Hardwire r0 = zero via CSR_RF_SINK (0x03) = (1 << 6) | 0 = 0x40 */
	csrw_imm 0x03, 0x40

	/* Disable S-mode interrupts during early init */
	csrw_imm 0x50, 0

	/* Set trap vector */
	li t0, %lo32(mahoraga_trap_entry)
	csrw 0x51, t0

	/* Initialize current (tp / r4) to init_task */
	li tp, %lo32(init_task)

	/* Initialize stack pointer to top of init_thread_union */
	li sp, %lo32(_init_stack_top)

	/* Jump into C kernel init */
	call start_kernel

.Lhalt:
	halt
	jump .Lhalt
