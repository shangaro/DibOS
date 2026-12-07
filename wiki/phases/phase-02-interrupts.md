---
title: "Phase 2 — Descriptor Tables, Interrupts, Long Mode"
type: phase
phase: 2
status: active
tags: [dibos, phase, gdt, idt, pic, interrupts, long-mode]
updated: 2026-09-16
---

# Phase 2 — Descriptor Tables, Interrupts, Long Mode

**Goal:** own the CPU's descriptor tables, handle exceptions and hardware IRQs.

**Exit criterion:** `make test-phase2` passes all ten checks. Concretely: a deliberate
divide-by-zero produces a panic naming `Divide Error`, the faulting EIP, a register
dump and at least one backtrace frame — instead of silently rebooting the VM.

> It is a **divide error**, not a page fault. Paging is still off until Phase 3, so an
> unmapped address does not exist yet — a wild pointer write simply goes to that
> physical address and faults nothing. `#DE` needs no memory management to occur.

## How this phase is set up

The scaffolding is written; the core logic is not. Each stub carries a
`=== YOUR CODE HERE ===` block with the algorithm, the hardware contract, and the
specific trap that bites people at that step.

Already provided, complete and working:

| File | Why it is given |
|---|---|
| `boot/isr_stubs.asm` | 48 entry stubs + the common save/restore path. Mechanical, but **read it** — it and `include/dibos/regs.h` are one data structure split across two languages |
| `boot/descriptor.asm` | `gdt_flush` / `idt_flush`. Shows why CS needs a far jump |
| `kernel/panic.c` | Diagnostics. You want these working *before* you start debugging |
| `kernel/string.c` | `memset`/`memcpy` — GCC emits calls to them whether you write them or not |
| `include/dibos/*.h` | Every struct, bit constant and port address, with the reasoning |
| `scripts/test-phase2.sh` | The exit criterion, written before the feature |

## Tasks

Each is independently testable. Do them in order — the dependencies are real.

- [ ] **1. `kernel/gdt.c`** — `gdt_set_entry` bit-splitting, then five flat descriptors,
      then `gdt_flush`. *Check:* the kernel keeps printing after the far jump.
- [ ] **2. `kernel/idt.c`** — `idt_set_gate`, then 32 exception + 16 IRQ gates, then
      `idt_flush`. *Depends on task 1*: gates reference `GDT_KERNEL_CODE`.
- [ ] **3. `kernel/isr.c`** — `isr_dispatch`: spurious check → handler → EOI → panic.
- [ ] **4. `kernel/pic.c`** — `pic_remap` ICW sequence, `pic_send_eoi`, masks, `pic_get_isr`.
- [ ] **5. `kernel/kmain.c`** — set `DIBOS_INTERRUPTS_READY` to 1. **Not before tasks 1–4**:
      `sti` with an empty IDT is an instant triple fault.
- [ ] **6. `kernel/pit.c`** — divisor maths, register the handler, unmask IRQ0.
- [ ] **7. `kernel/keyboard.c`** — read the scancode, translate, unmask IRQ1.

Then, to finish the phase as scoped in `ROADMAP.md`:

- [ ] **8. Long mode** — PML4 tables, `CR4.PAE`, `EFER.LME`, enable paging, far-jump to
      a 64-bit code segment. This is the largest single step; treat it as its own
      sub-project and expect triple faults.

## Read before starting

- OSTEP ch. 6 — Limited Direct Execution
- OSDev Wiki — GDT, IDT, 8259 PIC, Setting Up Long Mode
- Intel SDM Vol. 3A — ch. 3 (Protected-Mode Memory Management), ch. 6 (Interrupts)

## Debugging

```bash
make test-phase2                 # the checklist, showing exactly what is left
make debug                       # QEMU frozen at reset, gdbstub on :1234
make gdb                         # attach in a second terminal
```

A triple fault reboots QEMU silently and tells you nothing. Make it talk:

```bash
qemu-system-i386 -cdrom build/dibos.iso -d int,cpu_reset -display none -serial stdio
```

## Traps

_Append anything that costs more than an hour, then abstract it into `concepts/`._

Landmines already known to be waiting:

- **Missing EOI** — the timer ticks exactly once, then never again.
- **Spurious IRQ7/IRQ15** — phantom interrupts where the ISR bit is *not* set.
  Sending an EOI for one makes the PIC drop a later real interrupt.
- **ICW3 asymmetry** — the master takes a bitmask (`0x04`), the slave takes an ID (`2`).
- **Ordering** — GDT before IDT before PIC before devices; each depends on the last.
- **`sizeof` vs limit** — LGDT/LIDT want size *minus one*.
- **Frame pointers** — `-O2` implies `-fomit-frame-pointer`, which silently reduces
  every backtrace to zero frames. The Makefile passes `-fno-omit-frame-pointer` to
  prevent this; do not remove it. *(Found the hard way while building this scaffold.)*

## Log

_Append per session._

- 2026-12-07 — no Phase 2 code written. Phase 0–1 reviewed with the learner; vault repaired
  and beginner material added. Tasks 1–7 should wait until the learner has done the Phase 1
  experiments. Cross-phase plan lives in `openspec/changes/dibos-roadmap-specs/`; see
  [[adr-0003-32bit-interrupts-before-long-mode]]. Session: [[2026-12-07-phase-0-1-review]].

## Previous

[[phase-01-boot]]
