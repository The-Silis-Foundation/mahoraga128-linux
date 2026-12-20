/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Mahoraga-64 trap/interrupt/syscall entry (CONFIG_MMU=n).
 * Saves full pt_regs (304 bytes = 0x130, 16-byte aligned) matching
 * docs/abi_mahoraga64.md Section 2.4, dispatches to C, and restores on sret.
 * Preserves ALL GPRs including lowering scratch regs t0/t1.
 */

	.section .text,"ax"
	.globl mahoraga_trap_entry
	.align 3
mahoraga_trap_entry:
	/* Stash original t0 in sscratch (0x55), then save t1 and t0 first */
	csrw 0x55, t0
	li t0, %lo32(mahoraga_trap_regs + 0x030)
	st_d t0, t1
	csrr t1, 0x55
	li t0, %lo32(mahoraga_trap_regs + 0x028)
	st_d t0, t1

	/* Now t0 and t1 are free scratch regs; save remaining GPRs */
	li t0, %lo32(mahoraga_trap_regs + 0x008)
	st_d t0, ra
	li t0, %lo32(mahoraga_trap_regs + 0x010)
	st_d t0, sp
	li t0, %lo32(mahoraga_trap_regs + 0x018)
	st_d t0, gp
	li t0, %lo32(mahoraga_trap_regs + 0x020)
	st_d t0, tp
	li t0, %lo32(mahoraga_trap_regs + 0x038)
	st_d t0, t2
	li t0, %lo32(mahoraga_trap_regs + 0x040)
	st_d t0, s0
	li t0, %lo32(mahoraga_trap_regs + 0x048)
	st_d t0, s1
	li t0, %lo32(mahoraga_trap_regs + 0x050)
	st_d t0, a0
	li t0, %lo32(mahoraga_trap_regs + 0x058)
	st_d t0, a1
	li t0, %lo32(mahoraga_trap_regs + 0x060)
	st_d t0, a2
	li t0, %lo32(mahoraga_trap_regs + 0x068)
	st_d t0, a3
	li t0, %lo32(mahoraga_trap_regs + 0x070)
	st_d t0, a4
	li t0, %lo32(mahoraga_trap_regs + 0x078)
	st_d t0, a5
	li t0, %lo32(mahoraga_trap_regs + 0x080)
	st_d t0, a6
	li t0, %lo32(mahoraga_trap_regs + 0x088)
	st_d t0, a7
	li t0, %lo32(mahoraga_trap_regs + 0x090)
	st_d t0, s2
	li t0, %lo32(mahoraga_trap_regs + 0x098)
	st_d t0, s3
	li t0, %lo32(mahoraga_trap_regs + 0x0a0)
	st_d t0, s4
	li t0, %lo32(mahoraga_trap_regs + 0x0a8)
	st_d t0, s5
	li t0, %lo32(mahoraga_trap_regs + 0x0b0)
	st_d t0, s6
	li t0, %lo32(mahoraga_trap_regs + 0x0b8)
	st_d t0, s7
	li t0, %lo32(mahoraga_trap_regs + 0x0c0)
	st_d t0, s8
	li t0, %lo32(mahoraga_trap_regs + 0x0c8)
	st_d t0, s9
	li t0, %lo32(mahoraga_trap_regs + 0x0d0)
	st_d t0, s10
	li t0, %lo32(mahoraga_trap_regs + 0x0d8)
	st_d t0, s11
	li t0, %lo32(mahoraga_trap_regs + 0x0e0)
	st_d t0, t3
	li t0, %lo32(mahoraga_trap_regs + 0x0e8)
	st_d t0, t4
	li t0, %lo32(mahoraga_trap_regs + 0x0f0)
	st_d t0, t5
	li t0, %lo32(mahoraga_trap_regs + 0x0f8)
	st_d t0, t6

	/* Save CSRs and orig_a0 */
	csrr t1, 0x52
	li t0, %lo32(mahoraga_trap_regs + 0x000)
	st_d t0, t1
	csrr t1, 0x50
	li t0, %lo32(mahoraga_trap_regs + 0x100)
	st_d t0, t1
	csrr t1, 0x54
	li t0, %lo32(mahoraga_trap_regs + 0x108)
	st_d t0, t1
	csrr t1, 0x53
	li t0, %lo32(mahoraga_trap_regs + 0x110)
	st_d t0, t1
	csrr t1, 0x04
	li t0, %lo32(mahoraga_trap_regs + 0x118)
	st_d t0, t1
	li t0, %lo32(mahoraga_trap_regs + 0x120)
	st_d t0, a0

	/* Switch to per-task kernel stack for ANY U-mode trap (sstatus: SPP=0 -> 0x20 or 0x00) */
	csrr t1, 0x50
	li t0, 0x20
	cmp_eq_b0 t1, t0
	li t1, %lo32(2f)
	b0_jmp_reg t1
	csrr t1, 0x50
	li t0, 0x00
	cmp_eq_b0 t1, t0
	li t1, %lo32(1f)
	nb0_jmp_reg t1
2:
	li t0, %lo32(mahoraga_kernel_sp)
	ld_d sp, t0
1:
	li a0, %lo32(mahoraga_trap_regs)
	call mahoraga_dispatch_trap

mahoraga_restore_and_sret:
	/* Restore CSRs and all GPRs including t0/t1 */
	li t0, %lo32(mahoraga_trap_regs + 0x000)
	ld_d t1, t0
	csrw 0x52, t1
	li t0, %lo32(mahoraga_trap_regs + 0x100)
	ld_d t1, t0
	csrw 0x50, t1

	li t0, %lo32(mahoraga_trap_regs + 0x008)
	ld_d ra, t0
	li t0, %lo32(mahoraga_trap_regs + 0x010)
	ld_d sp, t0
	li t0, %lo32(mahoraga_trap_regs + 0x018)
	ld_d gp, t0
	li t0, %lo32(mahoraga_trap_regs + 0x020)
	ld_d tp, t0
	li t0, %lo32(mahoraga_trap_regs + 0x038)
	ld_d t2, t0
	li t0, %lo32(mahoraga_trap_regs + 0x040)
	ld_d s0, t0
	li t0, %lo32(mahoraga_trap_regs + 0x048)
	ld_d s1, t0
	li t0, %lo32(mahoraga_trap_regs + 0x050)
	ld_d a0, t0
	li t0, %lo32(mahoraga_trap_regs + 0x058)
	ld_d a1, t0
	li t0, %lo32(mahoraga_trap_regs + 0x060)
	ld_d a2, t0
	li t0, %lo32(mahoraga_trap_regs + 0x068)
	ld_d a3, t0
	li t0, %lo32(mahoraga_trap_regs + 0x070)
	ld_d a4, t0
	li t0, %lo32(mahoraga_trap_regs + 0x078)
	ld_d a5, t0
	li t0, %lo32(mahoraga_trap_regs + 0x080)
	ld_d a6, t0
	li t0, %lo32(mahoraga_trap_regs + 0x088)
	ld_d a7, t0
	li t0, %lo32(mahoraga_trap_regs + 0x090)
	ld_d s2, t0
	li t0, %lo32(mahoraga_trap_regs + 0x098)
	ld_d s3, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0a0)
	ld_d s4, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0a8)
	ld_d s5, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0b0)
	ld_d s6, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0b8)
	ld_d s7, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0c0)
	ld_d s8, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0c8)
	ld_d s9, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0d0)
	ld_d s10, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0d8)
	ld_d s11, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0e0)
	ld_d t3, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0e8)
	ld_d t4, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0f0)
	ld_d t5, t0
	li t0, %lo32(mahoraga_trap_regs + 0x0f8)
	ld_d t6, t0

	/* Restore t1 then t0 via sscratch */
	li t0, %lo32(mahoraga_trap_regs + 0x028)
	ld_d t1, t0
	csrw 0x55, t1
	li t0, %lo32(mahoraga_trap_regs + 0x030)
	ld_d t1, t0
	csrr t0, 0x55
	sret

	.globl __switch_to
	.align 3
__switch_to:
	/* Capture return PC from CSR_LINK into ra */
	csrr ra, 0x02

	/* Save callee-saved context of prev into mahoraga_sw_save[0..13] */
	li t0, %lo32(mahoraga_sw_save + 0x00)
	st_d t0, ra
	li t0, %lo32(mahoraga_sw_save + 0x08)
	st_d t0, sp
	li t0, %lo32(mahoraga_sw_save + 0x10)
	st_d t0, s0
	li t0, %lo32(mahoraga_sw_save + 0x18)
	st_d t0, s1
	li t0, %lo32(mahoraga_sw_save + 0x20)
	st_d t0, s2
	li t0, %lo32(mahoraga_sw_save + 0x28)
	st_d t0, s3
	li t0, %lo32(mahoraga_sw_save + 0x30)
	st_d t0, s4
	li t0, %lo32(mahoraga_sw_save + 0x38)
	st_d t0, s5
	li t0, %lo32(mahoraga_sw_save + 0x40)
	st_d t0, s6
	li t0, %lo32(mahoraga_sw_save + 0x48)
	st_d t0, s7
	li t0, %lo32(mahoraga_sw_save + 0x50)
	st_d t0, s8
	li t0, %lo32(mahoraga_sw_save + 0x58)
	st_d t0, s9
	li t0, %lo32(mahoraga_sw_save + 0x60)
	st_d t0, s10
	li t0, %lo32(mahoraga_sw_save + 0x68)
	st_d t0, s11

	/* Copy save->prev->thread and next->thread->save, update tp */
	call mahoraga_switch_copy

	/* Update tp = next and load next's saved context */
	li t0, %lo32(mahoraga_sw_next)
	ld_d tp, t0
	li t0, %lo32(mahoraga_sw_prev)
	ld_d a0, t0

	li t0, %lo32(mahoraga_sw_save + 0x00)
	ld_d ra, t0
	li t0, %lo32(mahoraga_sw_save + 0x08)
	ld_d sp, t0
	li t0, %lo32(mahoraga_sw_save + 0x10)
	ld_d s0, t0
	li t0, %lo32(mahoraga_sw_save + 0x18)
	ld_d s1, t0
	li t0, %lo32(mahoraga_sw_save + 0x20)
	ld_d s2, t0
	li t0, %lo32(mahoraga_sw_save + 0x28)
	ld_d s3, t0
	li t0, %lo32(mahoraga_sw_save + 0x30)
	ld_d s4, t0
	li t0, %lo32(mahoraga_sw_save + 0x38)
	ld_d s5, t0
	li t0, %lo32(mahoraga_sw_save + 0x40)
	ld_d s6, t0
	li t0, %lo32(mahoraga_sw_save + 0x48)
	ld_d s7, t0
	li t0, %lo32(mahoraga_sw_save + 0x50)
	ld_d s8, t0
	li t0, %lo32(mahoraga_sw_save + 0x58)
	ld_d s9, t0
	li t0, %lo32(mahoraga_sw_save + 0x60)
	ld_d s10, t0
	li t0, %lo32(mahoraga_sw_save + 0x68)
	ld_d s11, t0
	ret

	.globl ret_from_fork_kthread
	.align 3
ret_from_fork_kthread:
	/* a0 holds prev task from __switch_to */
	call schedule_tail
	mov a0, s0
	mov a1, s1
	call mahoraga_kthread_trampoline
	halt

	.globl mahoraga_enter_user
	.align 3
mahoraga_enter_user:
	/* a0 = entry PC, a1 = user sp; switch stack & jump via SRET */
	csrw 0x52, a0		/* sepc = entry */
	csrw_imm 0x50, 0x20	/* SPIE=1, SPP=0 (U-mode), SIE=0 */
	mov sp, a1
	sret

	.globl ret_from_fork_user
	.align 3
ret_from_fork_user:
	/* a0 holds prev task from __switch_to; child pt_regs is at sp */
	call schedule_tail
	csrw_imm 0x50, 0x100
	mov a0, sp
	call mahoraga_fork_copy_regs
	jump mahoraga_restore_and_sret
