/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Mahoraga-64 per-stack trap/interrupt/syscall entry (CONFIG_MMU=y, Sv39).
 * Uses sscratch to preserve t0 and mahoraga_tmp_t1/sp (while SIE=0) with zero
 * global pt_regs buffer: every trap and task owns its own 304-byte pt_regs
 * frame on its own kernel stack.
 */

	.macro add_sp_t0 imm
	li t0, \imm
	bundle64 0x40080010c0000000	/* sp -> ALU0.A */
	bundle64 0x4014001140000000	/* t0 -> ALU0.TRIG_ADD */
	nop
	bundle64 0x4000052040000000	/* ALU0.RES -> t0 */
	.endm

	.macro sub_sp_304
	li t0, -304
	bundle64 0x40080010c0000000	/* sp -> ALU0.A */
	bundle64 0x4014001140000000	/* t0 -> ALU0.TRIG_ADD */
	nop
	bundle64 0x4000022040000000	/* ALU0.RES -> sp */
	.endm

	.macro save_reg reg, off
	add_sp_t0 \off
	st_d t0, \reg
	.endm

	.macro load_reg reg, off
	add_sp_t0 \off
	ld_d \reg, t0
	.endm

	.section .bss
	.align 3
mahoraga_tmp_t1:
	.space 8
mahoraga_tmp_sp:
	.space 8

	.section .text,"ax"
	.globl mahoraga_trap_entry
	.align 3
mahoraga_trap_entry:
	/* Stash original t0 in sscratch (0x55) and t1 in mahoraga_tmp_t1 (SIE=0) */
	csrw 0x55, t0
	li t0, %lo32(mahoraga_tmp_t1)
	st_d t0, t1

	/* Check sstatus.SPP (U-mode: 0x20 or 0x00) */
	csrr t1, 0x50
	li t0, 0x20
	cmp_eq_b0 t1, t0
	li t0, %lo32(1f)
	b0_jmp_reg t0
	li t0, 0x00
	cmp_eq_b0 t1, t0
	li t0, %lo32(2f)
	nb0_jmp_reg t0

1:	/* Trapped from U-mode: switch to task_pt_regs(current) */
	li t0, %lo32(mahoraga_tmp_sp)
	st_d t0, sp
	li t0, %lo32(mahoraga_kernel_sp)
	ld_d sp, t0
	li t0, %lo32(mahoraga_tmp_sp)
	ld_d t1, t0
	save_reg t1, 0x010
	li t0, %lo32(3f)
	b0_jmp_reg t0
	jump 3f

2:	/* Trapped from S-mode: allocate pt_regs on live kernel stack */
	mov t1, sp
	sub_sp_304
	save_reg t1, 0x010

3:	/* sp now points to this trap's private struct pt_regs */
	save_reg ra,  0x008
	save_reg gp,  0x018
	save_reg tp,  0x020
	save_reg t2,  0x038
	save_reg s0,  0x040
	save_reg s1,  0x048
	save_reg a0,  0x050
	save_reg a1,  0x058
	save_reg a2,  0x060
	save_reg a3,  0x068
	save_reg a4,  0x070
	save_reg a5,  0x078
	save_reg a6,  0x080
	save_reg a7,  0x088
	save_reg s2,  0x090
	save_reg s3,  0x098
	save_reg s4,  0x0a0
	save_reg s5,  0x0a8
	save_reg s6,  0x0b0
	save_reg s7,  0x0b8
	save_reg s8,  0x0c0
	save_reg s9,  0x0c8
	save_reg s10, 0x0d0
	save_reg s11, 0x0d8
	save_reg t3,  0x0e0
	save_reg t4,  0x0e8
	save_reg t5,  0x0f0
	save_reg t6,  0x0f8

	/* Save original t0 (from sscratch) and t1 (from mahoraga_tmp_t1) */
	csrr t1, 0x55
	save_reg t1, 0x028
	li t0, %lo32(mahoraga_tmp_t1)
	ld_d t1, t0
	save_reg t1, 0x030

	/* Save CSRs and orig_a0 */
	csrr t1, 0x52
	save_reg t1, 0x000
	csrr t1, 0x50
	save_reg t1, 0x100
	csrr t1, 0x54
	save_reg t1, 0x108
	csrr t1, 0x53
	save_reg t1, 0x110
	csrr t1, 0x01		/* CSR_FLAGS incl. b0 (bit 5), b1 (bit 6) */
	save_reg t1, 0x118
	save_reg a0, 0x120

	/* Reload kernel current (tp) when trapping from U-mode */
	load_reg t1, 0x100
	li t0, 0x20
	cmp_eq_b0 t1, t0
	li t0, %lo32(4f)
	b0_jmp_reg t0
	li t0, 0x00
	cmp_eq_b0 t1, t0
	li t0, %lo32(5f)
	nb0_jmp_reg t0
4:
	li t0, %lo32(mahoraga_current)
	ld_d tp, t0
5:
	/* Call C trap dispatcher with a0 = struct pt_regs * (on stack) */
	mov a0, sp
	call mahoraga_dispatch_trap

	.globl ret_from_exception
	.align 3
ret_from_exception:
	/* Disable IRQs atomically before restoring trap CSRs and GPRs */
	csrw_imm 0x50, 0x100

	load_reg t1, 0x000
	csrw 0x52, t1

	load_reg ra,  0x008
	load_reg gp,  0x018
	load_reg tp,  0x020
	load_reg t2,  0x038
	load_reg s0,  0x040
	load_reg s1,  0x048
	load_reg a0,  0x050
	load_reg a1,  0x058
	load_reg a2,  0x060
	load_reg a3,  0x068
	load_reg a4,  0x070
	load_reg a5,  0x078
	load_reg a6,  0x080
	load_reg a7,  0x088
	load_reg s2,  0x090
	load_reg s3,  0x098
	load_reg s4,  0x0a0
	load_reg s5,  0x0a8
	load_reg s6,  0x0b0
	load_reg s7,  0x0b8
	load_reg s8,  0x0c0
	load_reg s9,  0x0c8
	load_reg s10, 0x0d0
	load_reg s11, 0x0d8
	load_reg t3,  0x0e0
	load_reg t4,  0x0e8
	load_reg t5,  0x0f0
	load_reg t6,  0x0f8

	/* Stash target t0 in sscratch and target t1 in mahoraga_tmp_t1 */
	load_reg t1, 0x028
	csrw 0x55, t1
	load_reg t1, 0x030
	li t0, %lo32(mahoraga_tmp_t1)
	st_d t0, t1

	/* Restore BOOL_RF predicate bits via CSR_FLAGS (0x01) */
	load_reg t1, 0x118
	csrw 0x01, t1

	/* Restore target sstatus (SIE=0, target SPP/SPIE) */
	load_reg t1, 0x100
	csrw 0x50, t1

	/* Restore target sp directly via LSU0.ADDR latch, then t1 and t0 */
	add_sp_t0 0x010
	ld_d sp, t0
	li t0, %lo32(mahoraga_tmp_t1)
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

	/* Copy save->prev->thread and next->thread->save, update tp/kernel_sp */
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
	jump ret_from_exception
