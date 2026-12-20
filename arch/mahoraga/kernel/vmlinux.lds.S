/* SPDX-License-Identifier: GPL-2.0 */
#include <asm-generic/vmlinux.lds.h>
#include <asm/page.h>
#include <asm/thread_info.h>

OUTPUT_ARCH(mahoraga64)
ENTRY(_start)

jiffies = jiffies_64;

#ifdef CONFIG_MMU
KERNEL_VA_BASE = CONFIG_PAGE_OFFSET + 0x00100000;
KERNEL_PA_BASE = 0x00100000;
#else
KERNEL_VA_BASE = CONFIG_PHYS_OFFSET;
KERNEL_PA_BASE = CONFIG_PHYS_OFFSET;
#endif

SECTIONS
{
	. = KERNEL_VA_BASE;
	_text = .;

	.head.text : AT(KERNEL_PA_BASE) ALIGN(8) {
		_stext = .;
		*(.head.text)
	}

	.text : AT(ADDR(.text) - KERNEL_VA_BASE + KERNEL_PA_BASE) ALIGN(8) {
		TEXT_TEXT
		SCHED_TEXT
		LOCK_TEXT
		_etext = .;
	}

	_sdata = .;
	RO_DATA(PAGE_SIZE)
	RW_DATA(64, PAGE_SIZE, THREAD_SIZE)
	EXCEPTION_TABLE(16)
	_edata = .;

	. = ALIGN(16);
	_init_stack_bottom = .;
	. += THREAD_SIZE;
	_init_stack_top = .;
	_trap_stack_bottom = .;
	. += 0x4000;
	_trap_stack_top = .;

	. = ALIGN(PAGE_SIZE);
	__init_begin = .;
	INIT_TEXT_SECTION(PAGE_SIZE)
	INIT_DATA_SECTION(16)
	. = ALIGN(PAGE_SIZE);
	__init_end = .;

	BSS_SECTION(8, 8, 8)

	_end = .;

#ifdef CONFIG_MMU
	early_pgd_pa = early_pgd - CONFIG_PAGE_OFFSET;
	_early_satp_const = (8 << 60) | (early_pgd_pa >> 12);
#endif

	STABS_DEBUG
	DWARF_DEBUG
	ELF_DETAILS
	DISCARDS
}
