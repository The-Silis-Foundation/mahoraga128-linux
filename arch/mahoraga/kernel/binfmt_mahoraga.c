// SPDX-License-Identifier: GPL-2.0
/*
 * Minimal NOMMU static ELF64 loader for native EM_MAHORAGA (0x4D48) binaries.
 * Registered via standard register_binfmt() so Linux executes /init directly
 * from initramfs using the native mahoraga64 ECALL syscall ABI.
 */
#include <linux/binfmts.h>
#include <linux/elf.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <uapi/linux/elf-em.h>

extern void mahoraga_enter_user(unsigned long entry, unsigned long sp);
static struct linux_binfmt mahoraga_format;

static int load_mahoraga_binary(struct linux_binprm *bprm)
{
	struct elf64_hdr *ehdr = (struct elf64_hdr *)bprm->buf;
	struct elf64_phdr *phdrs;
	unsigned long min_addr = ~0UL, max_addr = 0;
	unsigned long phdr_size, load_bias = 0;
	unsigned long user_sp;
	void *user_stack;
	int i, ret;

	if (memcmp(ehdr->e_ident, ELFMAG, SELFMAG) != 0)
		return -ENOEXEC;
	if (ehdr->e_ident[EI_CLASS] != ELFCLASS64 ||
	    ehdr->e_ident[EI_DATA] != ELFDATA2LSB)
		return -ENOEXEC;
	if (ehdr->e_type != ET_EXEC || ehdr->e_machine != EM_MAHORAGA)
		return -ENOEXEC;

	phdr_size = (unsigned long)ehdr->e_phnum * sizeof(struct elf64_phdr);
	phdrs = kmalloc(phdr_size, GFP_KERNEL);
	if (!phdrs)
		return -ENOMEM;

	{
		loff_t pos = ehdr->e_phoff;
		ret = kernel_read(bprm->file, phdrs, phdr_size, &pos);
		if (ret != (int)phdr_size) {
			kfree(phdrs);
			return -EIO;
		}
	}

	for (i = 0; i < ehdr->e_phnum; i++) {
		if (phdrs[i].p_type != PT_LOAD)
			continue;
		if (phdrs[i].p_vaddr < min_addr)
			min_addr = phdrs[i].p_vaddr;
		if (phdrs[i].p_vaddr + phdrs[i].p_memsz > max_addr)
			max_addr = phdrs[i].p_vaddr + phdrs[i].p_memsz;
	}
	if (min_addr >= max_addr) {
		kfree(phdrs);
		return -ENOEXEC;
	}

	/* Allocate contiguous NOMMU region for PT_LOAD segments (if needed) */
	if (min_addr < 0x02000000UL) {
		/* Allocate a fresh buffer inside valid RAM */
		unsigned long span = ALIGN(max_addr - min_addr, PAGE_SIZE);
		void *mem = kzalloc(span, GFP_KERNEL);
		if (!mem) {
			kfree(phdrs);
			return -ENOMEM;
		}
		load_bias = (unsigned long)mem - min_addr;
	}

	ret = begin_new_exec(bprm);
	if (ret) {
		kfree(phdrs);
		return ret;
	}
	set_binfmt(&mahoraga_format);
	setup_new_exec(bprm);

	for (i = 0; i < ehdr->e_phnum; i++) {
		unsigned long dst;
		loff_t pos;

		if (phdrs[i].p_type != PT_LOAD)
			continue;
		dst = phdrs[i].p_vaddr + load_bias;
		pos = phdrs[i].p_offset;
		if (phdrs[i].p_filesz > 0) {
			ssize_t n = kernel_read(bprm->file, (void *)dst,
						phdrs[i].p_filesz, &pos);
			if (n != (ssize_t)phdrs[i].p_filesz) {
				kfree(phdrs);
				return -EIO;
			}
		}
		if (phdrs[i].p_memsz > phdrs[i].p_filesz)
			memset((void *)(dst + phdrs[i].p_filesz), 0,
			       phdrs[i].p_memsz - phdrs[i].p_filesz);
	}

	/* Position-independent entry with 64 KiB aligned stack */
	user_stack = kzalloc(64 * 1024, GFP_KERNEL);
	if (!user_stack) {
		kfree(phdrs);
		return -ENOMEM;
	}
	user_sp = ((unsigned long)user_stack + 64 * 1024) & ~15UL;

	pr_info("binfmt_mahoraga: exec %s entry=0x%lx sp=0x%lx (bias=0x%lx)\n",
		bprm->filename, (unsigned long)ehdr->e_entry + load_bias,
		user_sp, load_bias);

	{
		unsigned long entry = (unsigned long)ehdr->e_entry + load_bias;
		kfree(phdrs);
		mahoraga_enter_user(entry, user_sp);
	}
	return 0;
}

static struct linux_binfmt mahoraga_format = {
	.module		= THIS_MODULE,
	.load_binary	= load_mahoraga_binary,
};

static int __init init_mahoraga_binfmt(void)
{
	register_binfmt(&mahoraga_format);
	return 0;
}
core_initcall(init_mahoraga_binfmt);
