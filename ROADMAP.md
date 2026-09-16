# DibOS Roadmap

Ten phases, roughly 33 weeks at a steady part-time pace. Each phase lists what you
build, what computer-science concept it actually teaches, and an **exit criterion** —
an observable test, not a feeling. Do not advance until the exit criterion passes.

Target: x86 (32-bit protected mode in Phases 0–1, long mode from Phase 2), booted by
GRUB2 via Multiboot2, emulated in QEMU, developed in GitHub Codespaces.

---

## Phase 0 — Environment · Week 1 · ✅ done

**Build:** devcontainer with gcc/nasm/qemu/grub/xorriso/gdb, Makefile, CI, `i686-elf`
cross-compiler script, serial-based test harness.

**Concepts:** reproducible builds, cross-compilation, the difference between a hosted
and a freestanding C environment, why `gcc -m32` on Linux is not the same as targeting
bare metal.

**Exit criterion:** `make info` reports a toolchain; `make test` is wired into CI.

---

## Phase 1 — Boot & first output · Weeks 2–3 · ✅ done

**Build:** Multiboot2 header, assembly entry stub, linker script loading at 1 MiB,
VGA text-mode driver at `0xB8000`, 16550 UART driver on COM1, combined console.

**Concepts:** x86 boot chain (BIOS → bootloader → kernel), real vs protected vs long
mode, ELF layout and linker scripts, memory-mapped I/O vs port-mapped I/O,
`.bss` and why the stack must be established before any C runs.

**Watch out for:** forgetting `KEEP()` on the Multiboot2 header (linker GCs it, GRUB
refuses the image); building with the host gcc and getting SSE instructions the CPU
has not been told to allow.

**Exit criterion:** `make test` prints `DIBOS_BOOT_OK` from a headless QEMU boot.

---

## Phase 2 — Descriptor tables, interrupts, long mode · Weeks 4–6

**Build:**
1. GDT with flat kernel code/data segments, replacing GRUB's.
2. IDT with 32 CPU exception handlers (`#DE`, `#PF`, `#GP`, `#DF`…) and a common stub
   that saves registers into a `struct registers`.
3. Remap the 8259 PIC away from vectors 0–31 (they collide with CPU exceptions),
   then move to the APIC.
4. PIT or APIC timer on IRQ0; PS/2 keyboard on IRQ1.
5. Switch to 64-bit long mode: build PML4 tables, set `CR4.PAE`, `EFER.LME`, enable
   paging, far-jump into a 64-bit code segment.
6. `panic()` with a register dump and stack backtrace.

**Concepts:** privilege rings, segmentation vs paging, the interrupt vector table,
hardware vs software interrupts, interrupt latency, the *reason* x86 has four modes.

**Watch out for:** the PIC's spurious IRQ7/IRQ15; forgetting EOI (interrupts stop
after one); triple faults, which silently reboot QEMU — use `-d int,cpu_reset`.

**Exit criterion:** deliberately divide by zero; the `#DE` handler prints the
exception name, faulting EIP, register dump and a backtrace instead of triple-faulting.
Typing on the keyboard echoes to serial.

Note it is a divide error and not a page fault: paging is still off at this stage, so
an unmapped address does not exist yet. Page-fault testing belongs to Phase 3.

---

## Phase 3 — Memory management · Weeks 7–9

**Build:**
1. Parse the Multiboot2 memory map into a physical frame allocator (bitmap first,
   then a buddy allocator).
2. Higher-half kernel: relocate to `0xFFFFFFFF80000000`, unmap the identity map.
3. Demand paging, copy-on-write groundwork, per-address-space page tables.
4. Kernel heap: `kmalloc`/`kfree`, then a slab allocator for fixed-size objects.

**Concepts:** virtual→physical translation, multi-level page tables, TLB and why you
must `invlpg`, internal vs external fragmentation, buddy vs slab vs bump allocators,
the higher-half convention and why every real kernel uses it.

**Exit criterion:** allocate and free 100 000 randomly-sized blocks in a loop without
corruption or leak; `kernel_end` and heap bounds reported correctly; a write to an
unmapped address now produces a real page fault naming the address via CR2 — the test
that could not exist in Phase 2 because paging was off.

---

## Phase 4 — Multitasking · Weeks 10–13

**Build:** kernel threads, context switch in assembly (save/restore callee-saved
registers + stack pointer), round-robin scheduler on the timer IRQ, then a multilevel
feedback queue. Spinlocks, mutexes, semaphores, condition variables. Sleep/wake queues.

**Concepts:** concurrency vs parallelism, preemption, context-switch cost, race
conditions, deadlock and the four Coffman conditions, priority inversion, scheduling
fairness, the convoy effect.

**Watch out for:** re-entering the scheduler from within an interrupt handler; stacks
that are too small (silent corruption of the adjacent thread); forgetting that a
spinlock held with interrupts enabled will deadlock against its own timer IRQ.

**Exit criterion:** ten threads increment a shared counter one million times each
behind a mutex; final value is exactly ten million, every time, across many runs.

---

## Phase 5 — User mode & system calls · Weeks 14–17

**Build:** TSS with `RSP0`, ring-3 page mappings marked user-accessible,
`syscall`/`sysret` (or `int 0x80`) entry path, a syscall dispatch table, an ELF64
loader, process abstraction, `fork`/`exec`/`exit`/`wait`, a minimal userspace libc.

**Concepts:** the user/kernel boundary, privilege escalation paths, why every pointer
from userspace is hostile until validated, the ABI contract of a syscall, process vs
thread, address-space isolation.

**Watch out for:** trusting a userspace pointer (instant privilege escalation); not
switching stacks on entry; clobbering `RCX`/`R11`, which `syscall` uses.

**Exit criterion:** a separately compiled ELF binary loads, runs in ring 3, calls
`write()` and `exit()`, and a malicious pointer argument is rejected rather than
crashing the kernel.

---

## Phase 6 — Storage & filesystem · Weeks 18–21

**Build:** virtio-blk driver (far simpler than AHCI, and QEMU-native), a block cache,
a VFS layer with `inode`/`dentry`/`file` abstractions, FAT32 read support, then
`dibfs` — your own filesystem with an on-disk superblock, inode table and bitmap
allocator. Write support and a `fsck`.

**Concepts:** block devices, inodes vs directory entries, the buffer cache, write-back
vs write-through, journaling and crash consistency, why `fsync` exists.

**Exit criterion:** create, write, close, reboot the VM, reopen and read back a file
with identical contents. Then pull the plug mid-write (kill QEMU) and have `fsck`
recover.

---

## Phase 7 — IPC & SMP · Weeks 22–25

**Build:** pipes, message queues, shared memory, signals. Then SMP: parse ACPI MADT,
send INIT/SIPI to application processors, per-CPU data via `GS` base, per-CPU run
queues with work stealing, IPIs and TLB shootdown.

**Concepts:** cache coherence (MESI), memory ordering and barriers, false sharing,
atomic instructions and `lock` prefix cost, lock-free data structures, Amdahl's law
made painfully concrete.

**Watch out for:** a global scheduler lock that destroys all scalability; forgetting
TLB shootdown, which produces bugs that only appear under load on multiple cores.

**Exit criterion:** four CPUs online, the mutex stress test from Phase 4 still returns
exactly ten million, and total throughput measurably exceeds the single-core number.

---

## Phase 8 — Networking · Weeks 26–30

**Build:** virtio-net driver, then the stack bottom-up: Ethernet → ARP → IPv4 → ICMP →
UDP → TCP. Socket API for userspace. Test against the host with QEMU user networking.

**Concepts:** protocol layering, checksums, endianness (`htons` exists for a reason),
TCP as a state machine, sliding windows, congestion control, Nagle vs delayed ACK,
head-of-line blocking.

**Exit criterion:** the host can `ping` DibOS and get replies; a userspace DibOS
program serves HTTP and `curl` from the Codespace terminal renders the page.

---

## Phase 9 — Shell & userland · Weeks 31–33

**Build:** `dsh` with fork/exec, pipelines, redirection, job control, environment
variables. Core utilities: `ls`, `cat`, `echo`, `ps`, `kill`, `mkdir`, `rm`, `cp`.
Package it all into a bootable disk image.

**Concepts:** process groups and sessions, file-descriptor inheritance, how a shell is
"just" fork + dup2 + exec, terminal line discipline.

**Exit criterion:** `ls /bin | cat > out.txt` works from the DibOS prompt, and the
result survives a reboot.

---

## Phase 10 — Advanced & hardening · Ongoing

Loadable kernel modules and symbol resolution. ACPI for clean shutdown/reboot and
power states. Security: W^X, SMEP/SMAP, KASLR, stack canaries, guard pages. Profiling
and a `perf`-style sampler. Optional stretch goals: a framebuffer GUI, SMP-aware
RCU, a port to RISC-V or AArch64 — the latter teaches you which of your assumptions
were really about x86 rather than about operating systems.

---

## Working rhythm

For every phase, in order:

1. **Read first.** OSTEP chapter + OSDev Wiki page + the relevant Intel SDM section.
2. **Write the exit-criterion test before the feature.** It forces a concrete definition of done.
3. **Implement in the smallest steps that still boot.** Never let the build stay broken overnight.
4. **Tag the commit** — `v0.1-boot`, `v0.2-interrupts`, `v0.3-memory` …
5. **Write the wiki note while it is still confusing**, not after it makes sense. The
   confusion is the content; once it is obvious you will no longer remember what was hard.

## Non-negotiables

- CI must stay green. A kernel that does not boot is not a kernel.
- Every bug that costs more than an hour becomes a `wiki/concepts/` note.
- No feature without an observable test — in a kernel, "it seems to work" means
  "it corrupts memory somewhere else".
