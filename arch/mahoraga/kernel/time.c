// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/time.h>
#include <linux/clocksource.h>
#include <linux/jiffies.h>
#include <linux/hardirq.h>
#include <linux/sched.h>
#include <linux/timer.h>
#include <linux/sched/cputime.h>
#include <asm/csr.h>

#define CLINT_MTIMECMP	((volatile unsigned long *)(CONFIG_MAHORAGA_CLINT_BASE + 0x4000UL))
#define CLINT_MTIME	((volatile unsigned long *)(CONFIG_MAHORAGA_CLINT_BASE + 0xBFF8UL))
#define MAHORAGA_TIMER_INTERVAL 200000UL

static void mahoraga_timer_program_next(void)
{
	*CLINT_MTIMECMP = *CLINT_MTIME + MAHORAGA_TIMER_INTERVAL;
}

extern void update_process_times(int user_tick);
extern void irq_work_run(void);
void mahoraga_timer_irq(void)
{
	mahoraga_timer_program_next();
	irq_enter();
	jiffies_64++;
	update_process_times(0);
	irq_work_run();
	irq_exit();
}

void __init time_init(void)
{
	mahoraga_timer_program_next();
}
