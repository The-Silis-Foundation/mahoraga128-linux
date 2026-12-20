// SPDX-License-Identifier: GPL-2.0
#include <linux/console.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/memblock.h>
#include <linux/mm.h>
#include <linux/printk.h>
#include <linux/start_kernel.h>
#include <asm/csr.h>
#include <asm/page.h>
#include <asm/sections.h>
#include <asm/setup.h>

pgd_t swapper_pg_dir[1];

static void early_uart_putc(char c)
{
	volatile unsigned char *uart =
		(volatile unsigned char *)CONFIG_MAHORAGA_EARLY_UART_BASE;
	*uart = (unsigned char)c;
}

static void early_uart_puts(const char *s)
{
	while (*s) {
		if (*s == '\n')
			early_uart_putc('\r');
		early_uart_putc(*s++);
	}
}

static void mahoraga_con_write(struct console *con, const char *s,
			       unsigned int n)
{
	while (n--) {
		if (*s == '\n')
			early_uart_putc('\r');
		early_uart_putc(*s++);
	}
}

static struct console mahoraga_early_con = {
	.name	= "mh_early",
	.write	= mahoraga_con_write,
	.flags	= CON_BOOT,
	.index	= -1,
};

void __init setup_arch(char **cmdline_p)
{
	unsigned long cfg0 = csr_read(CSR_MARCH_CFG0);
	unsigned long cfg1 = csr_read(CSR_MARCH_CFG1);
	unsigned long cfg2 = csr_read(CSR_MARCH_CFG2);
	unsigned long cfg3 = csr_read(CSR_MARCH_CFG3);

	*cmdline_p = boot_command_line;
	strscpy(boot_command_line, CONFIG_MAHORAGA_CMDLINE, COMMAND_LINE_SIZE);

	memblock_add(PHYS_OFFSET, 63 * 1024 * 1024UL);
	memblock_reserve(PHYS_OFFSET, (unsigned long)_end - PHYS_OFFSET);
	min_low_pfn = PFN_UP(PHYS_OFFSET);
	max_low_pfn = max_pfn = PFN_DOWN(PHYS_OFFSET + 63 * 1024 * 1024UL);

	pr_info("Mahoraga-64 MARCH_CFG: %08lx %08lx %08lx %08lx\n",
		cfg0, cfg1, cfg2, cfg3);
}

void __init paging_init(void)
{
	/* NOMMU: direct physical addressing */
}

void __init mem_init(void)
{
	/* memblock freed by generic mm_core_init() in Linux 7.4 */
}
