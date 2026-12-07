---
title: "ADR-0003: Finish interrupts in 32-bit, then port to 64-bit long mode"
type: decision
status: proposed
date: 2026-12-07
tags: [dibos, decision, long-mode, toolchain, phase-2]
---

# ADR-0003: Finish interrupts in 32-bit, then port to 64-bit long mode

Source: `openspec/changes/dibos-roadmap-specs/design.md`, decisions D1 and D2. Status stays
`proposed` until the learner confirms it and the first step is implemented.

## Plain-language summary

The kernel currently runs in 32-bit mode. Later phases need 64-bit mode. Two orders are
possible: switch to 64-bit first, or finish the interrupt work in 32-bit first and then
switch. We choose the second, so that when the switch inevitably crashes silently, the
interrupt code is already known to work and the crash can only be the switch.

## Context

- Phase 2 is already scaffolded for 32-bit: `i686-elf` compiler, `nasm -f elf32`,
  `qemu-system-i386`, `u32` register types, and a `panic()` that follows the saved `EBP`
  chain.
- Phases 3, 5 and 7 assume 64-bit: kernel in the upper half of memory at
  `0xFFFFFFFF80000000`, ELF64 programs, `syscall`, per-CPU data in the `GS` register.
- A *triple fault* (see [[glossary]]) during the mode switch resets the machine with no
  message.

## Decision

1. Complete Phase 2 tasks 1–7 (GDT, IDT, dispatch, PIC, timer, keyboard) in 32-bit and get
   `make test-phase2` passing.
2. Then do the long-mode port as its own step: switch the compiler to `x86_64-elf` with
   `-mcmodel=kernel`, and the emulator to `qemu-system-x86_64`.
3. Keep the boot code as 32-bit instructions in its own section of an ELF64 file. GRUB
   enters in 32-bit mode; the trampoline then turns on PAE, sets `EFER.LME`, enables
   paging and far-jumps into 64-bit code.
4. `include/dibos/regs.h` and `boot/isr_stubs.asm` change together, and `panic()` moves from
   `EBP`/`EIP` to `RBP`/`RIP` in the same step; the test greps for `EIP|RIP`.

## Rationale

- Debugging interrupts and a mode switch at the same time makes a silent reset impossible
  to attribute. Proving the interrupt code first turns the switch into a *port with a
  passing test as the safety net*.
- Keeping a 32-bit ELF and converting it with `objcopy` was rejected: two file formats to
  debug, and GDB and symbolised backtraces work better with a real ELF64.

## Consequences

**Gained:** a diagnosable path to 64-bit; interrupt handling understood in the simpler
32-bit world first.

**Given up:** the interrupt code is written twice in part (register structures, gate
format, `panic()`); the learner meets the 64-bit versions later.

## Revisit if

The long-mode port reveals that 32-bit interrupt code cannot be ported cheaply enough to
justify finishing it first.

Related: [[adr-0002-grub-multiboot2]] · [[phase-02-interrupts]] · [[adr-0004-serial-markers-and-debug-exit-tests]]
