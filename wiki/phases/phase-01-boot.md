---
title: "Phase 1 — Boot and First Output"
type: phase
phase: 1
status: done
tags: [dibos, phase, boot, multiboot2, vga, serial]
updated: 2026-09-16
---

# Phase 1 — Boot and First Output

**Goal:** get a Multiboot2 kernel loaded by GRUB2 and printing to both VGA text mode
and the COM1 serial port.

**Exit criterion:** `make test` boots the ISO headlessly and finds `DIBOS_BOOT_OK`
on the serial console. ✅ met.

## Built

| Artifact | Purpose |
|---|---|
| `boot/multiboot2.asm` | Multiboot2 header + `_start`, installs the boot stack, calls `kmain` |
| `boot/linker.ld` | Loads at 1 MiB, keeps the header in the first 32 KiB, exports `kernel_end` |
| `kernel/vga.c` | 80×25 text mode at `0xB8000`, scrolling, hardware cursor |
| `kernel/serial.c` | 16550 UART, 38400 baud, polled, with loopback self-test |
| `kernel/console.c` | Fans output to both sinks; hex/dec formatting |
| `scripts/test-boot.sh` | Boots under QEMU with `-serial file:`, greps for the marker |

## Concepts this phase actually taught

- [[x86-boot-chain]] — BIOS → GRUB → kernel, and what state the CPU is in at `_start`
- [[multiboot2-handshake]] — the magic/checksum contract, and why `KEEP()` matters
- [[mmio-vs-port-io]] — why VGA is a pointer write but the UART needs `outb`
- [[freestanding-c]] — what you lose without a libc and what the compiler still gives you

## Start here if you are the learner

Phase 1 was built by an agent. For the from-zero explanation, experiments and check
questions see [[phase-01-explained-from-zero]]; terms are in [[glossary]]; your progress
is in [[learning-state]]. The four concept notes above assume more background.

## Traps hit

_Provenance: this list was written by the agent, not found by the learner (see
[[learning-state]], 2026-12-07)._

- **The linker may garbage-collect the Multiboot2 header — but not in the current build.**
  Experiment E1 (2026-12-07, Codespace, host `gcc -m32`): removing `KEEP()` still builds,
  passes `grub-file`, and prints `DIBOS_BOOT_OK`, because the Makefile does not pass
  `--gc-sections`, so the linker keeps unreferenced sections. Adding
  `-Wl,--gc-sections` with `KEEP()` removed makes the `grub-file` header check fail,
  which is the symptom this note originally described. `KEEP()` guards against a flag
  that is not turned on yet. The original claim that this was hit in DibOS was never
  reproduced. Diagnose with `grub-file --is-x86-multiboot2 build/dibos.elf`.
- **No display in Codespaces.** VGA output is invisible there — serial is the real
  console. Every print goes to both, always.
- **Host `gcc` is not a cross-compiler.** It can emit SSE and assume a libc. `-m32
  -ffreestanding -mno-sse` is a workaround; `make toolchain` is the fix.

## Verify

```bash
make clean && make test
```

## Next

[[phase-02-interrupts]]
