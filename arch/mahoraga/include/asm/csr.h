/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_CSR_H
#define _ASM_MAHORAGA_CSR_H

/* Mahoraga-64 CSR numbers (docs/abi_mahoraga64.md, docs/arch_discovery.md) */
#define CSR_LINK	0x02
#define CSR_RF_SINK	0x03
#define CSR_FLAGS	0x04

#define CSR_MARCH_CFG0	0x4A
#define CSR_MARCH_CFG1	0x4B
#define CSR_MARCH_CFG2	0x4C
#define CSR_MARCH_CFG3	0x4D
#define CSR_SMT_MODE	0x4E

#define CSR_SSTATUS	0x50
#define CSR_STVEC	0x51
#define CSR_SEPC	0x52
#define CSR_SCAUSE	0x53
#define CSR_STVAL	0x54
#define CSR_SSCRATCH	0x55
#define CSR_SATP	0x56

#define SSTATUS_SIE	(1UL << 1)
#define SSTATUS_SPIE	(1UL << 5)
#define SSTATUS_SPP	(1UL << 8)
#define SSTATUS_SUM	(1UL << 18)
#define SSTATUS_MXR	(1UL << 19)

#define SATP_MODE_SV39	(8UL << 60)
#define SATP_PPN_MASK	((1UL << 44) - 1UL)

#ifndef __ASSEMBLY__
static inline unsigned long csr_read(unsigned int csr)
{
	unsigned long val;
	switch (csr) {
	case CSR_MARCH_CFG0:
		asm volatile("csrr %0, 0x4A" : "=r"(val));
		break;
	case CSR_MARCH_CFG1:
		asm volatile("csrr %0, 0x4B" : "=r"(val));
		break;
	case CSR_MARCH_CFG2:
		asm volatile("csrr %0, 0x4C" : "=r"(val));
		break;
	case CSR_MARCH_CFG3:
		asm volatile("csrr %0, 0x4D" : "=r"(val));
		break;
	case CSR_SSTATUS:
		asm volatile("csrr %0, 0x50" : "=r"(val));
		break;
	case CSR_STVEC:
		asm volatile("csrr %0, 0x51" : "=r"(val));
		break;
	case CSR_SEPC:
		asm volatile("csrr %0, 0x52" : "=r"(val));
		break;
	case CSR_SCAUSE:
		asm volatile("csrr %0, 0x53" : "=r"(val));
		break;
	case CSR_STVAL:
		asm volatile("csrr %0, 0x54" : "=r"(val));
		break;
	case CSR_SSCRATCH:
		asm volatile("csrr %0, 0x55" : "=r"(val));
		break;
	case CSR_SATP:
		asm volatile("csrr %0, 0x56" : "=r"(val));
		break;
	default:
		val = 0;
		break;
	}
	return val;
}

static inline void csr_write(unsigned int csr, unsigned long val)
{
	switch (csr) {
	case CSR_SSTATUS:
		asm volatile("csrw 0x50, %0" :: "r"(val) : "memory");
		break;
	case CSR_STVEC:
		asm volatile("csrw 0x51, %0" :: "r"(val) : "memory");
		break;
	case CSR_SEPC:
		asm volatile("csrw 0x52, %0" :: "r"(val) : "memory");
		break;
	case CSR_SSCRATCH:
		asm volatile("csrw 0x55, %0" :: "r"(val) : "memory");
		break;
	case CSR_SATP:
		asm volatile("csrw 0x56, %0" :: "r"(val) : "memory");
		break;
	default:
		break;
	}
}
#endif

#endif /* _ASM_MAHORAGA_CSR_H */
