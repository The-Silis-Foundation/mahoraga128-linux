// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/printk.h>
#include <linux/syscalls.h>
#include <linux/unistd.h>
#include <asm/ptrace.h>
#include <asm/csr.h>

struct pt_regs mahoraga_trap_regs;

extern void mahoraga_timer_irq(void);
extern void * const sys_call_table[];

typedef asmlinkage long (*syscall_fn_t)(unsigned long, unsigned long,
					unsigned long, unsigned long,
					unsigned long, unsigned long);

static void trap_uart_putc(char c)
{
	volatile unsigned char *uart =
		(volatile unsigned char *)CONFIG_MAHORAGA_EARLY_UART_BASE;
	if (c == '\n')
		*uart = '\r';
	*uart = (unsigned char)c;
}

static int trap_uart_getc(void)
{
	volatile unsigned char *uart =
		(volatile unsigned char *)CONFIG_MAHORAGA_EARLY_UART_BASE;
	volatile unsigned char *lsr =
		(volatile unsigned char *)(CONFIG_MAHORAGA_EARLY_UART_BASE + 5);
	while (!(*lsr & 0x01))
		cpu_relax();
	return (int)*uart;
}

void __init trap_init(void)
{
}

asmlinkage void mahoraga_dispatch_trap(struct pt_regs *regs)
{
	unsigned long scause = regs->cause;

	/* Supervisor timer interrupt: bit 63 set, cause 5 */
	if (scause == ((1UL << 63) | 5UL)) {
		mahoraga_timer_irq();
		return;
	}

	/* ECALL from U-mode (8) or S-mode (9) */
	if (scause == 8UL || scause == 9UL) {
		unsigned long nr = regs->a7;
		syscall_fn_t fn;

		regs->epc += 8;

		/* Direct console I/O for NOMMU /init before /dev/console */
		if (nr == __NR_write && (regs->orig_a0 == 1 || regs->orig_a0 == 2)) {
			const char *buf = (const char *)regs->a1;
			unsigned long len = regs->a2;
			unsigned long i;
			for (i = 0; i < len; i++)
				trap_uart_putc(buf[i]);
			regs->a0 = (long)len;
			return;
		}
		if (nr == __NR_read && regs->orig_a0 == 0) {
			char *buf = (char *)regs->a1;
			unsigned long len = regs->a2;
			unsigned long i = 0;
			while (i < len) {
				int c = trap_uart_getc();
				buf[i++] = (char)c;
				if (c == '\n' || c == '\r')
					break;
			}
			regs->a0 = (long)i;
			return;
		}
		if (nr == __NR_exit || nr == __NR_exit_group) {
			volatile unsigned int *syscon =
				(volatile unsigned int *)CONFIG_MAHORAGA_SYSCON_BASE;
			*syscon = 0x5555;
			for (;;)
				;
		}

		if (nr < __NR_syscalls) {
			fn = (syscall_fn_t)sys_call_table[nr];
			regs->a0 = fn(regs->orig_a0, regs->a1, regs->a2,
				      regs->a3, regs->a4, regs->a5);
		} else {
			regs->a0 = -ENOSYS;
		}
		return;
	}

	pr_emerg("Mahoraga-64 trap: scause=0x%lx sepc=0x%lx stval=0x%lx\n",
		 scause, regs->epc, regs->badaddr);
	for (;;)
		;
}

void show_regs(struct pt_regs *regs)
{
	pr_info("epc=%016lx ra=%016lx sp=%016lx\n",
		regs->epc, regs->ra, regs->sp);
}
