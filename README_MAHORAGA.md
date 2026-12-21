# Linux `7.4.0-rc7` Port for Mahoraga64 (`mahoraga128-linux`)

[![Mahoraga128 RTL](https://img.shields.io/badge/RTL-mahoraga128-1f6feb?style=flat-square&logo=github)](https://github.com/The-Silis-Foundation/mahoraga128)
[![LLVM / Clang-24](https://img.shields.io/badge/Compiler-llvm--mahoraga128-0969da?style=flat-square&logo=llvm)](https://github.com/The-Silis-Foundation/llvm-mahoraga128)
[![OpenASIP Bare-Metal](https://img.shields.io/badge/Bare--Metal-openasip--mahoraga128-8957e5?style=flat-square&logo=github)](https://github.com/The-Silis-Foundation/openasip-mahoraga128)
[![MMU](https://img.shields.io/badge/MMU-Sv39-238636?style=flat-square)]()
[![Userspace](https://img.shields.io/badge/Userspace-musl%201.2.5%20%2B%20BusyBox%201.36.1-d29922?style=flat-square)]()

Native **`arch/mahoraga`** port of Linux `7.4.0-rc7` for the 64-bit **Mahoraga TTA-SWAR** processor (`CONFIG_MMU=y`, `Sv39`), built entirely with [`llvm-mahoraga128`](https://github.com/The-Silis-Foundation/llvm-mahoraga128) (`clang-24` + `ld.lld`).

> **Fork discipline:** Upstream Linux (`master`) is kept untouched at its base commit (`1e61db4fe`). All Mahoraga work lives on **`mahoraga/main`** and short-lived `mahoraga/*` feature branches with DCO sign-offs (`git commit -s`). Upstream `README` is intentionally preserved.

---

## Features

- **High-VA `Sv39` paging:** Boots at `0xffffffff80100000` with `swapper_pg_dir` activated in `paging_init()`, `VMALLOC_START = PAGE_OFFSET + PGDIR_SIZE` (`0xffffffffc0000000`, `PGD[511]`), demand-paged `mmap`, COW `fork`/`wait4`, and `VM_GROWSDOWN` stack expansion.
- **Standard ELF64 userspace:** Uses unmodified `fs/binfmt_elf.c` loading `EM_MAHORAGA` (`0x4D48`) static `musl-1.2.5` + `BusyBox 1.36.1` binaries.
- **Per-stack trap/IRQ entry:** Atomic `sscratch` U/S stack swap with private 304-byte `pt_regs` on every kernel stack, ignored-signal dequeue (`get_signal`), and syscall restart (`-ERESTARTSYS` / `-ERESTARTNOHAND` / `-ERESTARTNOINTR`).
- **Interrupts & console:** CLINT timer (`mtime`/`mtimecmp`), sparse IRQ 1 descriptor (`mahoraga-plic`), and IRQ-driven 16550A `serial8250` `ttyS0` console (`irq = 1`).
- **Full 64-bit `asm-generic` syscall table:** Including `getdents64`, `newfstat`, `newfstatat`, `statx`, `openat`, `pipe2`, `dup3`, `mmap`, `clone`, `wait4`, `reboot`, and clean `syscon` `poweroff`/`reboot`.
- **Hardware discovery:** `/proc/cpuinfo` exposes `isa: mahoraga64-tta-swar`, `mmu: sv39`, and `MARCH_CFG0..3`.

---

## Build

```bash
export PATH="/path/to/llvm-mahoraga128/build/bin:$PATH"
make -j$(nproc) ARCH=mahoraga LLVM=1 \
  CC="clang --target=mahoraga64-unknown-linux-gnu" \
  LD=ld.lld AR=llvm-ar NM=llvm-nm OBJCOPY=llvm-objcopy OBJDUMP=llvm-objdump STRIP=llvm-strip \
  HOSTCC=gcc HOSTLD=ld.bfd KBUILD_HOSTLDFLAGS="" \
  vmlinux
```

To run `vmlinux`, use `mahoraga64_fast_sim` from [`mahoraga128`](https://github.com/The-Silis-Foundation/mahoraga128) (`make test-fast64` builds `build/mahoraga64_fast_sim`). See `mahoraga128/sw/userspace/README.md` for reproducing the `musl-1.2.5` + `BusyBox 1.36.1` `initramfs`.
