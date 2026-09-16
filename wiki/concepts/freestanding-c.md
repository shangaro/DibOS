---
title: Freestanding C
type: concept
tags: [dibos, concept, toolchain, c]
portable: true
updated: 2026-09-16
---

# Freestanding C

**Abstracted lesson:** most of what feels like "the C language" is actually the standard
library plus a runtime the operating system provides. In a kernel you *are* the operating
system, so you get the language and almost nothing else.

## The mechanism

The C standard defines two conformance modes:

| | Hosted | Freestanding |
|---|---|---|
| Entry point | `main()` | whatever the linker says |
| Library | full libc | only `<stdint.h>`, `<stddef.h>`, `<stdbool.h>`, `<limits.h>`, `<stdarg.h>`, `<float.h>`, `<iso646.h>` |
| Startup | `crt0` zeroes `.bss`, runs constructors | you do it |
| `malloc`, `printf`, `memcpy` | provided | **you write them** |

DibOS compiles with:

```
-ffreestanding      do not assume libc semantics for known function names
-nostdlib           do not link crt0 or libc
-fno-stack-protector    the canary would call __stack_chk_fail, which does not exist
-mno-red-zone       the 128-byte leaf-function red zone is clobbered by interrupts
-mno-sse -mno-mmx   the FPU/SSE state is not enabled yet; emitting SSE triple-faults
-fno-pic -no-pie    there is no dynamic loader to relocate anything
```

## The invariant

`-ffreestanding` does **not** stop GCC emitting calls to `memcpy`, `memset`, `memmove`
and `memcmp`. The compiler generates them from struct assignments and array
initialisers even when you never wrote the call. You must supply all four yourself, or
link fails with errors pointing at code that appears to contain no function calls.

`-lgcc` is also required: 64-bit division, modulo and some shifts on 32-bit targets
compile down to libgcc helper routines such as `__udivdi3`.

## How to diagnose it in one command

```bash
nm -u build/dibos.elf     # undefined symbols = things you still owe the linker
```

An empty result means the kernel is self-contained.

## Where else this bites

Embedded firmware, WebAssembly without a runtime, eBPF, and bootloaders — any target
where code runs before or outside an OS. The same question always applies: *who provides
the runtime here?* In a kernel, the answer is nobody.

## Related

- [[phase-01-boot]]
- [[x86-boot-chain]]
