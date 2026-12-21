// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/mm.h>
#include <linux/memblock.h>
#include <linux/seq_file.h>
#include <asm/csr.h>
#include <asm/page.h>
#include <asm/pgtable.h>
#include <asm/tlbflush.h>

int show_unhandled_signals = 1;

#ifdef CONFIG_MMU
pgd_t swapper_pg_dir[PTRS_PER_PGD] __aligned(PAGE_SIZE);

pgprot_t vm_get_page_prot(vm_flags_t vm_flags)
{
	unsigned long prot = _PAGE_BASE | _PAGE_USER;
	if (vm_flags & VM_READ)
		prot |= _PAGE_READ;
	if (vm_flags & VM_WRITE)
		prot |= _PAGE_WRITE;
	if (vm_flags & VM_EXEC)
		prot |= _PAGE_EXEC;
	return __pgprot(prot);
}

extern pgd_t early_pgd[PTRS_PER_PGD];

void __init paging_init(void)
{
	memcpy(swapper_pg_dir, early_pgd, sizeof(swapper_pg_dir));
	csr_write(CSR_SATP, (8UL << 60) | (__pa(swapper_pg_dir) >> PAGE_SHIFT));
	local_flush_tlb_all();
}
#else
pgd_t swapper_pg_dir[1];

void __init paging_init(void)
{
}
#endif

void __init mem_init(void)
{
}

static void *c_start(struct seq_file *m, loff_t *pos)
{
	return *pos < 1 ? (void *)1 : NULL;
}
static void *c_next(struct seq_file *m, void *v, loff_t *pos)
{
	(*pos)++;
	return NULL;
}
static void c_stop(struct seq_file *m, void *v)
{
}
static int c_show(struct seq_file *m, void *v)
{
	seq_printf(m, "processor\t: 0\n");
	seq_printf(m, "isa\t\t: mahoraga64-tta-swar\n");
	seq_printf(m, "mmu\t\t: %s\n", IS_ENABLED(CONFIG_MMU) ? "sv39" : "none");
	seq_printf(m, "march_cfg0\t: %08lx\n", csr_read(CSR_MARCH_CFG0));
	seq_printf(m, "march_cfg1\t: %08lx\n", csr_read(CSR_MARCH_CFG1));
	seq_printf(m, "march_cfg2\t: %08lx\n", csr_read(CSR_MARCH_CFG2));
	seq_printf(m, "march_cfg3\t: %08lx\n", csr_read(CSR_MARCH_CFG3));
	return 0;
}

const struct seq_operations cpuinfo_op = {
	.start	= c_start,
	.next	= c_next,
	.stop	= c_stop,
	.show	= c_show,
};
