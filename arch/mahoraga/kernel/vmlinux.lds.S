/* SPDX-License-Identifier: GPL-2.0 */
#include <asm-generic/vmlinux.lds.h>
#include <asm/page.h>
#include <asm/thread_info.h>

OUTPUT_ARCH(mahoraga64)
ENTRY(_start)

jiffies = jiffies_64;

SECTIONS
{
	. = CONFIG_PHYS_OFFSET;
	_text = .;

	.head.text : ALIGN(8) {
		_stext = .;
		*(.head.text)
	}

	.text : ALIGN(8) {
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

	STABS_DEBUG
	DWARF_DEBUG
	ELF_DETAILS
	DISCARDS
}
