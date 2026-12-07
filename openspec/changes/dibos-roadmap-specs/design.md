# Design

## Context

Observed state of the repo (Phase 0–1 done, Phase 2 scaffolded, not yet implemented):

- Build targets 32-bit: `i686-elf` (or `gcc -m32` fallback), `nasm -f elf32`, `qemu-system-i386`, `u32` register types, `panic()` walking the saved **EBP** chain.
- `make test` boots headlessly and greps serial for `DIBOS_BOOT_OK`; the kernel then `hlt`-loops, so every run waits out the full timeout (25 s).
- `make test-phase2` is deliberately not in CI until it passes; incomplete features sit behind `DIBOS_INTERRUPTS_READY`.
- Roadmap Phase 2 ends with the switch to long mode; Phases 3, 5, 7 assume 64-bit (higher-half at `0xFFFFFFFF80000000`, ELF64, `syscall`, `GS`-base per-CPU data).

Requirements live in `specs/`; this document records the decisions that cut across them.

## Goals / Non-Goals

**Goals:**
- One consistent path from today's 32-bit scaffold to the 64-bit kernel all later phases need.
- A test mechanism cheap and uniform enough that "write the exit test first" is practical in all ten phases.
- A dependency order that lets each phase be built on a booting, tested kernel.

**Non-Goals:**
- Designing each subsystem's internals (page-table walker, TCP state machine…). Each phase's design is done when that phase starts, informed by the phase's wiki note.
- Performance targets beyond the roadmap's exit criteria.

## Decisions

### D1. Finish Phase 2 tasks 1–7 in 32-bit, then do the long-mode port as its own step
Tasks 1–7 in `wiki/phases/phase-02-interrupts.md` are already scaffolded for 32-bit and the exit criterion (`Divide Error`, EIP, backtrace) is testable there. Long mode (task 8) is then a *port with a passing test as the safety net*, rather than debugging interrupts and a mode switch at once.
*Alternative:* jump to long mode first. Rejected: a triple fault during the mode switch is undiagnosable if the IDT is also unproven.

### D2. Long mode: x86_64-elf toolchain, 32-bit boot trampoline inside an ELF64 image
After D1, switch `CROSS` to `x86_64-elf`, `-mcmodel=kernel` (needed for the higher half in Phase 3), keep `-mno-red-zone -mno-sse…`. Boot code stays `bits 32` in its own section assembled with `nasm -f elf64`; GRUB's Multiboot2 loader enters at a 32-bit entry and the trampoline does PAE → `EFER.LME` → paging → far jump. `qemu-system-x86_64` replaces `qemu-system-i386`. First task of that step: confirm `grub-file --is-x86-multiboot2` still accepts the ELF64 image (the existing Makefile check).
*Alternative:* keep an ELF32 image and `objcopy` it. Rejected: two formats to debug, and symbolized backtraces/GDB want real ELF64.
`include/dibos/regs.h` and `boot/isr_stubs.asm` are "one data structure split across two languages" (per the phase note), so they change together and `panic()` switches from EBP/EIP to RBP/RIP in the same step. The spec says "faulting instruction pointer" so `test-phase2.sh` greps need an `EIP|RIP` alternation.

### D3. APIC split across Phase 2 and Phase 7
Roadmap Phase 2 says "then move to the APIC". Enabling the Local APIC and calibrating its timer against the PIT only needs the architectural base (`IA32_APIC_BASE` MSR, mapped MMIO) and fits after long mode. IOAPIC routing of device IRQs needs the ACPI MADT, which Phase 7 parses for SMP anyway. Decision: Phase 2 ends with LAPIC timer + PIC still routing keyboard; Phase 7 moves device IRQs to the IOAPIC and masks the PIC.
*Alternative:* hard-code the IOAPIC address in Phase 2. Rejected: works in QEMU but teaches the wrong thing.

### D4. In-QEMU tests report through serial markers plus `isa-debug-exit`
Add `-device isa-debug-exit,iobase=0xf4,iosize=0x04` to the test QEMU command line. A test build writes to port `0xf4` after printing its verdict, so QEMU exits with a status the script can use immediately. This fixes the 25-second wait per test and gives a hard fail on panic. Serial markers stay the source of detail (the spec's "decide only from serial and exit status"). Per-phase scripts share one helper (`scripts/lib-test.sh`: boot, capture, `check`/`check_absent`) lifted from the current `test-phase2.sh`.
*Alternative:* a separate in-kernel test framework with a registry. Rejected as premature; a marker per behaviour matches how the existing scripts already work.

### D5. Test-only kernel entry points, compile-time selected
Stress tests (heap 100 000 allocs, mutex 10 M increments, kill-mid-write, SMP throughput) run as a `kmain` mode chosen by a build flag (`-DDIBOS_TEST=heap`) passed via `make test-phaseN`, producing a separate ISO per test. The default ISO stays the boot-OK ISO, so `make test` and the "green main" requirement are untouched.
*Alternative:* Multiboot command-line argument. Viable later when userland exists; the flag is simplest now.

### D6. Dependency order and where the roadmap's order stays as-is
Roadmap order holds, with these explicit hard dependencies: heap (3) needs frame allocator + paging; scheduler (4) needs the timer from (2) and heap/stacks from (3); user mode (5) needs paging per address space (3) and threads (4); filesystem (6) needs the heap and block IRQs; SMP (7) needs APIC (D3), per-CPU data, and the Phase 4 mutex test; networking (8) needs PCI/virtio from (6) and userspace sockets need (5); shell (9) needs fork/exec/pipes/FS. The virtio PCI transport is built once in Phase 6 and reused by Phase 8.

### D7. Syscall mechanism: `syscall`/`sysret`
Roadmap allows `int 0x80`. Choose `syscall`/`sysret`: it is the x86-64 mechanism, forces the lesson on `MSR_STAR/LSTAR/SFMASK`, per-thread kernel stack switching (no hardware stack switch as with an interrupt gate) and `RCX`/`R11` clobbering. User-pointer validation (spec: syscall-interface) is a single choke point used by every syscall.

### D8. Filesystem order: VFS first, FAT32 read-only second, `dibfs` third
FAT32 gives a real on-disk format with known-good images from the host (`mkfs.vfat`, `mtools`) to test the VFS against, before `dibfs` introduces both a new format and write paths. Crash consistency (fsck, then journaling if time permits) comes after basic write works; the roadmap names `fsck` as the required recovery mechanism, journaling stays optional.

### D9. Hardening items are ordered by what they depend on
W^X needs per-section permissions from the linker script (Phase 3 mappings). SMEP/SMAP need user/kernel copy routines already centralized by D7. KASLR needs a relocatable or position-independent higher-half image — do last, because it conflicts with `-mcmodel=kernel` and absolute addressing (see risks).

## Risks / Trade-offs

- **Roadmap exit criterion "host can `ping` DibOS" cannot be met with QEMU user networking.** SLIRP does not forward host-originated ICMP to the guest; only TCP/UDP via `hostfwd`. → Phase 8 tests: guest-originated ping to the SLIRP gateway `10.0.2.2` (automatable in CI), `curl` through `hostfwd` for HTTP, and host→guest `ping` only via a TAP device when the Codespace permits `/dev/net/tun` (manual). The spec (`network-stack`) is written protocol-level so any of these satisfies it; `ROADMAP.md` wording should be corrected when Phase 8 starts.
- **SMP throughput test under TCG may not scale** if QEMU runs vCPUs on one host thread. → Use `-accel tcg,thread=multi` (or KVM if `/dev/kvm` exists); check this before relying on the assertion, and fall back to asserting CPUs-online plus correctness.
- **Mode-switch triple faults** are silent. → Always keep `qemu -d int,cpu_reset` in a `make debug-faults` target, and D1 keeps the IDT proven first.
- **KASLR vs. `-mcmodel=kernel`** → implement in the last hardening step, or scope it to randomizing the heap/stack/mmap bases first and record the downgrade in the phase note.
- **Scope**: ~33 weeks of work in one change. → Each phase is independently verifiable and tagged; this change is the plan, not one atomic deliverable. Tasks are grouped by phase so apply can proceed one phase at a time and stop at any exit criterion.
- **Test ISO per test (D5)** increases build time. → Acceptable; objects are shared and only `kmain` mode differs.

## Migration Plan

Not a deployment. Order of repository changes: (1) Phase 2 tasks 1–7 as scaffolded; (2) test harness helper + `isa-debug-exit`; (3) long-mode port (D1/D2) with Phase 2 test green in 64-bit; (4) continue by phase. Rollback is `git revert` of a phase; each phase ends tagged and green.

## Open Questions

- Journaling for `dibfs`: decide when Phase 6 write support is working (does not change specs; `fsck` is the required guarantee).
- Whether the userspace libc stays hand-rolled or ports a small existing one (e.g. musl subset) — decide at Phase 5; the spec only requires a minimal freestanding library.
