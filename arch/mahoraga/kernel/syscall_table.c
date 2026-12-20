// SPDX-License-Identifier: GPL-2.0
#include <linux/syscalls.h>
#include <asm/unistd.h>

asmlinkage long sys_rt_sigreturn(void)
{
	return -ENOSYS;
}

asmlinkage long sys_mmap(unsigned long addr, unsigned long len,
			 unsigned long prot, unsigned long flags,
			 unsigned long fd, unsigned long pgoff)
{
	return -ENOSYS;
}

#undef __SYSCALL
#define __SYSCALL(nr, call) [nr] = (call),
#undef __SYSCALL_WITH_COMPAT
#define __SYSCALL_WITH_COMPAT(nr, native, compat) __SYSCALL(nr, native)

void * const sys_call_table[__NR_syscalls] = {
	[0 ... __NR_syscalls - 1] = sys_ni_syscall,
#include <asm/syscall_table_64.h>
};
