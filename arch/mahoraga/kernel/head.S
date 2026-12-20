/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Mahoraga-64 kernel entry point.
 * Under CONFIG_MMU=y, sets up early Sv39 identity + high-VA gigapages,
 * enables satp (MODE=8), drops to S-mode at 0xFFFFFFFF80100000+, and
 * calls start_kernel().
 */

	.section .head.text,"ax"
	.globl _start
_start:
	/* Hardwire r0 = zero via CSR_RF_SINK (0x03) = (1 << 6) | 0 = 0x40 */
	csrw_imm 0x03, 0x40

	/* Disable S-mode interrupts during early init */
	csrw_imm 0x50, 0

#ifdef CONFIG_MMU
	/*
	 * Early Sv39 boot page table (1 GiB leaf gigapages):
	 *   VPN2[0]   (0x0000000000000000..0x3FFFFFFF) -> PA 0x0 (V|R|W|X|A|D = 0xCF)
	 *   VPN2[510] (0xFFFFFFFF80000000..0xBFFFFFFF) -> PA 0x0 (V|R|W|X|G|A|D = 0xEF)
	 */
	li t0, %lo32(early_pgd_pa)
	li t1, 0xCF
	st_d t0, t1

	li t0, %lo32(early_pgd_pa + 510 * 8)
	li t1, 0xEF
	st_d t0, t1

	/* Load precomputed 64-bit satp = (8 << 60) | (early_pgd_pa >> 12) */
	li t0, %lo32(_early_satp_val_pa)
	ld_d t1, t0
	csrw 0x56, t1
	sfence.vma

	/* Drop to S-mode at high-VA mahoraga_high_va_entry via SRET */
	li t0, %lo32(mahoraga_high_va_entry)
	csrw 0x52, t0
	csrw_imm 0x50, 0x100	/* SPP=1 (S-mode), SIE=0 */
	sret

	.align 3
_early_satp_val:
	.quad _early_satp_const
_early_satp_val_pa = _early_satp_val - CONFIG_PAGE_OFFSET

	.section .text,"ax"
	.globl mahoraga_high_va_entry
mahoraga_high_va_entry:
#endif
	/* Set high-VA (or NOMMU) trap vector */
	li t0, %lo32(mahoraga_trap_entry)
	csrw 0x51, t0

	/* Initialize current (tp / r4) to init_task */
	li tp, %lo32(init_task)

	/* Initialize stack pointer to top of init_thread_union */
	li sp, %lo32(init_stack + 0x4000)

	/* Jump into C kernel init */
	call start_kernel

.Lhalt:
	halt
	jump .Lhalt

#ifdef CONFIG_MMU
	.section .data,"aw"
	.align 12
	.globl early_pgd
early_pgd:
	.space 4096
#endif
