---
title: "Phase 2 — Descriptor Tables, Interrupts, Long Mode"
type: phase
phase: 2
status: active
tags: [dibos, phase, gdt, idt, interrupts, long-mode]
updated: 2026-09-16
---

# Phase 2 — Descriptor Tables, Interrupts, Long Mode

**Goal:** own the CPU's descriptor tables, handle exceptions and hardware IRQs, then
move to 64-bit long mode.

**Exit criterion:** dereferencing `0xDEADBEEF` produces a page-fault handler dump
(faulting address, error code, backtrace) instead of a triple-fault reboot; keyboard
input echoes to serial.

## Plan

- [ ] GDT with flat kernel code/data segments, replacing GRUB's
- [ ] IDT with all 32 CPU exception vectors
- [ ] Common ISR stub saving a `struct registers`
- [ ] Remap the 8259 PIC off vectors 0–31
- [ ] PIT timer on IRQ0
- [ ] PS/2 keyboard on IRQ1, echoing to console
- [ ] `panic()` with register dump and stack backtrace
- [ ] Long-mode switch: PML4, `CR4.PAE`, `EFER.LME`, paging on, far jump to 64-bit CS
- [ ] Deliberate page fault handled cleanly — the exit criterion

## Read before starting

- OSTEP ch. 6 (Limited Direct Execution)
- OSDev Wiki: GDT, IDT, 8259 PIC, Setting Up Long Mode
- Intel SDM Vol. 3A, ch. 3 (Protected-Mode Memory Management) and ch. 6 (Interrupts)

## Log

_Append what was built, per session._

## Traps

_Append anything that cost more than an hour. Then abstract it into `concepts/`._

Expected landmines, from the roadmap:
- Spurious IRQ7/IRQ15 from the PIC
- Missing EOI — interrupts fire exactly once, then never again
- Triple faults silently reboot QEMU; use `-d int,cpu_reset` to see the cause

## Previous

[[phase-01-boot]]
