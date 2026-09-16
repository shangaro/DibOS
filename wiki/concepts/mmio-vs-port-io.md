---
title: Memory-Mapped vs Port-Mapped I/O
type: concept
tags: [dibos, concept, io, hardware]
portable: true
updated: 2026-09-16
---

# Memory-Mapped vs Port-Mapped I/O

**Abstracted lesson:** x86 has two entirely separate address spaces. C can only express
one of them, so the other requires inline assembly — and the compiler must be told not
to optimise away accesses to either.

## The mechanism

**Memory-mapped I/O (MMIO).** The device occupies physical RAM addresses. VGA text
mode lives at `0xB8000`; writing a `u16` there puts a character on screen. Plain
pointer arithmetic works.

```c
#define VGA_MEMORY ((volatile u16 *)0xB8000)
VGA_MEMORY[0] = ('A' | (0x0F << 8));
```

**Port-mapped I/O (PMIO).** A separate 64 KiB space reachable *only* via the `IN` and
`OUT` instructions. There is no C syntax for it. The 16550 UART, the 8259 PIC, the PIT
and the PS/2 controller all live here.

```c
static inline void outb(u16 port, u8 value) {
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}
```

## The invariant

**`volatile` on every MMIO pointer, `volatile` on every I/O asm block.** Without it the
compiler is entitled to assume that writing a value nobody reads back is dead code, and
to delete it — or to reorder two writes that the hardware requires in order. The
device's side effects are invisible to the optimiser.

Programming order also matters to the hardware itself: the UART's baud divisor can only
be written while `DLAB=1`, so `serial_init` must set and clear that bit around the
right two writes.

## How to diagnose it in one command

```bash
objdump -d build/dibos.elf | grep -E 'outb?|inb?|movw.*0xb8'
```

If a store you wrote is missing from the disassembly, the `volatile` is missing too.

## Where else this bites

Embedded register access, lock-free code, and signal handlers all fail the same way:
the compiler optimises against a model of the machine that does not include the side
effect you care about. `volatile` addresses visibility only — it is **not** an atomicity
or memory-ordering primitive, which is a separate trap waiting in Phase 7.

## Related

- [[phase-01-boot]]
