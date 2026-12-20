// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/irq.h>
#include <linux/irqdesc.h>
#include <linux/hardirq.h>

static void mahoraga_ext_irq_nop(struct irq_data *d)
{
}

static struct irq_chip mahoraga_ext_irqchip = {
	.name		= "mahoraga-plic",
	.irq_enable	= mahoraga_ext_irq_nop,
	.irq_disable	= mahoraga_ext_irq_nop,
	.irq_mask	= mahoraga_ext_irq_nop,
	.irq_unmask	= mahoraga_ext_irq_nop,
	.irq_ack	= mahoraga_ext_irq_nop,
	.irq_eoi	= mahoraga_ext_irq_nop,
};

void mahoraga_ext_irq(void)
{
	irq_enter();
	generic_handle_irq(1);
	irq_exit();
}

void __init init_IRQ(void)
{
	irq_set_chip_and_handler(1, &mahoraga_ext_irqchip, handle_level_irq);
}
