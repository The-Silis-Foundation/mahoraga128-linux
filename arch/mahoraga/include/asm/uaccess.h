/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_UACCESS_H
#define _ASM_MAHORAGA_UACCESS_H

#include <linux/string.h>
#include <asm/csr.h>
#include <asm-generic/access_ok.h>

static inline unsigned long __enable_user_access(void)
{
	unsigned long old = csr_read(CSR_SSTATUS);
	csr_write(CSR_SSTATUS, old | SSTATUS_SUM);
	return old;
}

static inline void __disable_user_access(unsigned long old)
{
	csr_write(CSR_SSTATUS, old);
}

static inline unsigned long
raw_copy_from_user(void *to, const void __user *from, unsigned long n)
{
	unsigned long flags = __enable_user_access();
	memcpy(to, (__force const void *)from, n);
	__disable_user_access(flags);
	return 0;
}

static inline unsigned long
raw_copy_to_user(void __user *to, const void *from, unsigned long n)
{
	unsigned long flags = __enable_user_access();
	memcpy((__force void *)to, from, n);
	__disable_user_access(flags);
	return 0;
}

static inline unsigned long
__clear_user(void __user *to, unsigned long n)
{
	unsigned long flags = __enable_user_access();
	memset((__force void *)to, 0, n);
	__disable_user_access(flags);
	return 0;
}

#define __clear_user __clear_user
#define INLINE_COPY_FROM_USER
#define INLINE_COPY_TO_USER

#include <asm-generic/uaccess.h>

#endif /* _ASM_MAHORAGA_UACCESS_H */
