/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _ASM_MAHORAGA_UACCESS_H
#define _ASM_MAHORAGA_UACCESS_H

#include <linux/string.h>
#include <asm-generic/access_ok.h>

static inline unsigned long
raw_copy_from_user(void *to, const void __user *from, unsigned long n)
{
	memcpy(to, (__force const void *)from, n);
	return 0;
}

static inline unsigned long
raw_copy_to_user(void __user *to, const void *from, unsigned long n)
{
	memcpy((__force void *)to, from, n);
	return 0;
}

#define INLINE_COPY_FROM_USER
#define INLINE_COPY_TO_USER

#include <asm-generic/uaccess.h>

#endif /* _ASM_MAHORAGA_UACCESS_H */
