/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_ELF_H
#define _ASM_MAHORAGA_ELF_H

#include <uapi/linux/elf-em.h>
#include <asm/ptrace.h>
#include <asm/byteorder.h>

#define ELF_ARCH	EM_MAHORAGA
#define ELF_CLASS	ELFCLASS64
#define ELF_DATA	ELFDATA2LSB

#define elf_check_arch(x) ((x)->e_machine == EM_MAHORAGA)

typedef unsigned long elf_greg_t;
#define ELF_NGREG (sizeof(struct user_regs_struct) / sizeof(elf_greg_t))
typedef elf_greg_t elf_gregset_t[ELF_NGREG];
typedef unsigned long elf_fpregset_t[1];

#define ELF_EXEC_PAGESIZE	4096
#define ELF_ET_DYN_BASE		(TASK_SIZE / 3 * 2)
#define ELF_HWCAP		(0)
#define ELF_PLATFORM		("mahoraga64")

#endif /* _ASM_MAHORAGA_ELF_H */
