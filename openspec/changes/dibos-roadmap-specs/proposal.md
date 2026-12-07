# Proposal

## Why

`ROADMAP.md` says *what* to build and gives one-line exit criteria, but nothing states the
behaviour each subsystem must have, the cross-phase decisions that connect them, or how
"done" is checked in CI. Phase 2 is already scaffolded around a 32-bit kernel while later
phases (higher-half at `0xFFFFFFFF80000000`, ELF64 loader, `syscall`/`sysret`) assume long
mode, and that gap — toolchain, ELF format, register width — is not recorded anywhere.
The project's purpose is learning how to build an OS, so each capability also needs a
stated concept and an observable test, or the learning does not stick.

## What Changes

- Add one capability spec per durable kernel behaviour, covering Phases 0–10, each with
  testable requirements and scenarios derived from the roadmap's exit criteria.
- Add a design document that records the cross-cutting decisions: the 32→64-bit
  transition, the in-QEMU test protocol, the dependency order between subsystems, and
  where the roadmap's wording needs adjusting (APIC timing, host `ping` under QEMU user
  networking).
- Add a phase-ordered task list. Per roadmap rule, the first task of every phase is the
  exit-criterion test script, written before the feature.
- No kernel code is changed by this change; it is planning only.

## Capabilities

### New Capabilities
- `build-and-test-harness`: reproducible build, serial-marker test protocol, per-phase `make test-phaseN`, CI gating.
- `boot-and-console`: Multiboot2 entry, serial + VGA console, boot-OK marker (Phases 0–1, already built).
- `cpu-exceptions-and-interrupts`: GDT, IDT, PIC/APIC, timer, keyboard, panic diagnostics.
- `long-mode-entry`: 32-bit → 64-bit transition and the 64-bit kernel environment.
- `physical-memory`: Multiboot2 memory map, bitmap then buddy frame allocator.
- `virtual-memory`: higher-half kernel, per-address-space page tables, page-fault reporting, demand paging.
- `kernel-heap`: `kmalloc`/`kfree` and slab allocator.
- `scheduling`: kernel threads, context switch, round-robin then MLFQ, sleep/wake.
- `synchronization`: spinlocks, mutexes, semaphores, condition variables.
- `syscall-interface`: ring-3 entry/exit, dispatch table, user-pointer validation.
- `process-management`: ELF64 loader, `fork`/`exec`/`exit`/`wait`, userspace libc.
- `block-storage`: virtio-blk driver and block cache.
- `filesystem`: VFS layer, FAT32 read, `dibfs` with write support and `fsck`.
- `ipc`: pipes, message queues, shared memory, signals.
- `smp`: ACPI MADT, AP bring-up, per-CPU data and run queues, IPIs, TLB shootdown.
- `network-stack`: virtio-net, Ethernet/ARP/IPv4/ICMP/UDP/TCP.
- `socket-api`: userspace sockets over the network stack.
- `shell-and-userland`: `dsh`, core utilities, bootable disk image.
- `kernel-hardening`: modules, ACPI power, W^X, SMEP/SMAP, KASLR, canaries, guard pages, profiling.
- `learning-workflow`: wiki note per phase, concept note per expensive bug, tagged releases.

### Modified Capabilities

None — `openspec/specs/` is empty; existing Phase 0–1 behaviour is captured as new specs.

## Impact

- New files only under `openspec/changes/dibos-roadmap-specs/`.
- On later apply: `Makefile` (target switch to `x86_64-elf`, per-phase test targets),
  `boot/*.asm` (ELF64, long-mode trampoline), `scripts/test-phase*.sh`,
  `.github/workflows/ci.yml`, `wiki/phases/*`, `ROADMAP.md` (two wording corrections, see design).
- Out of scope: UEFI boot, non-x86 ports (Phase 10 stretch only), GUI, real-hardware support.
