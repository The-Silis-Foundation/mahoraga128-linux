// SPDX-License-Identifier: GPL-2.0
#include <linux/console.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/memblock.h>
#include <linux/mm.h>
#include <linux/platform_device.h>
#include <linux/printk.h>
#include <linux/serial_8250.h>
#include <linux/start_kernel.h>
#include <asm/csr.h>
#include <asm/page.h>
#include <asm/sections.h>
#include <asm/setup.h>

void __init setup_arch(char **cmdline_p)
{
	unsigned long cfg0 = csr_read(CSR_MARCH_CFG0);
	unsigned long cfg1 = csr_read(CSR_MARCH_CFG1);
	unsigned long cfg2 = csr_read(CSR_MARCH_CFG2);
	unsigned long cfg3 = csr_read(CSR_MARCH_CFG3);
	unsigned long mem_start = PHYS_OFFSET + 0x00100000UL;
	unsigned long mem_size = 63 * 1024 * 1024UL;

	*cmdline_p = boot_command_line;
	strscpy(boot_command_line, CONFIG_MAHORAGA_CMDLINE, COMMAND_LINE_SIZE);

	memblock_add(mem_start, mem_size);
	memblock_reserve(mem_start, __pa(_end) - mem_start);
	min_low_pfn = PFN_UP(mem_start);
	max_low_pfn = max_pfn = PFN_DOWN(mem_start + mem_size);

	pr_info("Mahoraga-64 MARCH_CFG: %08lx %08lx %08lx %08lx\n",
		cfg0, cfg1, cfg2, cfg3);
	{
		extern void __init paging_init(void);
		paging_init();
	}
}

#ifdef CONFIG_SERIAL_8250
static struct plat_serial8250_port mahoraga_uart_ports[] = {
	{
		.mapbase	= 0x10000000UL,
		.membase	= (void __iomem *)CONFIG_MAHORAGA_EARLY_UART_BASE,
		.irq		= 1,
		.uartclk	= 1843200,
		.regshift	= 0,
		.iotype		= UPIO_MEM,
		.flags		= UPF_SKIP_TEST | UPF_FIXED_PORT | UPF_FIXED_TYPE,
		.type		= PORT_16550A,
	},
	{ }
};

static struct platform_device mahoraga_uart_dev = {
	.name	= "serial8250",
	.id	= PLAT8250_DEV_PLATFORM,
	.dev	= {
		.platform_data = mahoraga_uart_ports,
	},
};

static int __init mahoraga_init_uart(void)
{
	return platform_device_register(&mahoraga_uart_dev);
}
arch_initcall(mahoraga_init_uart);
#endif
