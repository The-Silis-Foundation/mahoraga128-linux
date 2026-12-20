// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/time.h>
#include <linux/clocksource.h>
#include <linux/jiffies.h>
#include <asm/csr.h>

#define CLINT_MTIMECMP	((volatile unsigned long *)(CONFIG_MAHORAGA_CLINT_BASE + 0x4000UL))
#define CLINT_MTIME	((volatile unsigned long *)(CONFIG_MAHORAGA_CLINT_BASE + 0xBFF8UL))
#define MAHORAGA_TIMER_INTERVAL 50000UL

static void mahoraga_timer_program_next(void)
{
	*CLINT_MTIMECMP = *CLINT_MTIME + MAHORAGA_TIMER_INTERVAL;
}

void mahoraga_timer_irq(void)
{
	mahoraga_timer_program_next();
	jiffies_64++;
}

void __init time_init(void)
{
	mahoraga_timer_program_next();
}
