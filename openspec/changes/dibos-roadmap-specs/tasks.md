# Tasks

Apply one group at a time. Each group begins with its exit-criterion test (written first) and ends with a tag and a wiki phase note update. Do not start a group until the previous group's final test passes.

## 1. Test harness (cross-cutting, before Phase 2 work continues)

- [ ] 1.1 Extract `check`/`check_absent`/boot-and-capture from `scripts/test-phase2.sh` into `scripts/lib-test.sh`; verify `make test` and `make test-phase2` still behave as before
- [ ] 1.2 Add `isa-debug-exit` to the test QEMU command line and a kernel helper that exits QEMU with pass/fail; verify `make test` finishes in under 5 s and a forced panic yields a non-zero status
- [ ] 1.3 Add `make debug-faults` (`-d int,cpu_reset`); verify it prints a reset trace when `DIBOS_INTERRUPTS_READY` is set with an empty IDT
- [ ] 1.4 Add compile-time test selection (`make test-phaseN TEST=...` → `-DDIBOS_TEST=`); verify the default ISO is unchanged and still passes `make test`
- [ ] 1.5 Wire graduated phase tests into `.github/workflows/ci.yml` as a list; verify CI runs `make test` plus the list

## 2. Phase 2 — Interrupts (32-bit), per `wiki/phases/phase-02-interrupts.md`

- [ ] 2.1 `kernel/gdt.c` flat descriptors and `gdt_flush`; verify the kernel prints after the far jump
- [ ] 2.2 `kernel/idt.c` 32 exception + 16 IRQ gates; verify with `make test-phase2` that IDT checks pass
- [ ] 2.3 `kernel/isr.c` dispatch with spurious check, EOI, panic; verify unit behaviour via serial markers
- [ ] 2.4 `kernel/pic.c` remap, EOI, masks, ISR read; verify the timer ticks more than once
- [ ] 2.5 Dedicated `#DF` stack (IST in long mode / task gate in 32-bit); verify a forced stack-overflow fault reports `Double Fault` instead of resetting
- [ ] 2.6 Set `DIBOS_INTERRUPTS_READY` to 1; verify `DIBOS_PHASE2_OK` on serial and `make test` still green
- [ ] 2.7 `kernel/pit.c` at 100 Hz and `kernel/keyboard.c` echo; verify tick count after one second and typed-key echo with QEMU `-serial` input
- [ ] 2.8 Divide-by-zero probe passes `make test-phase2` (all ten checks); add it to CI and tag `v0.2-interrupts-32`

## 3. Phase 2 — Long mode

- [ ] 3.1 Build `x86_64-elf` cross-compiler (extend `scripts/build-toolchain.sh`) and switch the Makefile (`-mcmodel=kernel`, `elf64`, `qemu-system-x86_64`); verify `make info` and `grub-file --is-x86-multiboot2` accept the image
- [ ] 3.2 32-bit trampoline: CPUID long-mode check, PML4/PDPT/PD identity map, PAE, `EFER.LME`, paging, far jump; verify serial prints "long mode" from 64-bit C, and a CPU-without-LM path prints an error (test with `-cpu qemu32`)
- [ ] 3.3 Widen `regs.h`/`isr_stubs.asm` to 64-bit together; port `panic()` to RBP/RIP and 16 general registers; verify with the `EIP|RIP` Phase 2 test
- [ ] 3.4 Port GDT/IDT (16-byte gates, IST) and re-run the divide-by-zero probe in long mode; verify `make test-phase2` passes in 64-bit
- [ ] 3.5 Enable the Local APIC and calibrate its timer against the PIT; verify tick rate within 5 % of 100 Hz
- [ ] 3.6 Record the traps in the phase note, write concept notes for any >1 h bug, tag `v0.2-interrupts`

## 4. Phase 3 — Memory management

- [ ] 4.1 Write `test-phase3.sh` (heap stress, bounds report, page-fault-on-unmapped); verify it fails for the right reasons
- [ ] 4.2 Parse the Multiboot2 memory map; verify reported free frames match QEMU `-m` less reserved regions
- [ ] 4.3 Bitmap frame allocator honouring reserved ranges; verify alloc-to-exhaustion never returns a reserved frame
- [ ] 4.4 Replace with a buddy allocator; verify the coalescing scenario (alloc all, free all, max-order alloc succeeds)
- [ ] 4.5 Higher-half relocation (linker script + boot mapping), then unmap the identity map; verify symbol addresses ≥ `0xFFFFFFFF80000000`
- [ ] 4.6 Page-fault handler with CR2 and decoded error code; verify an unmapped write reports the address and "not present"
- [ ] 4.7 Page-table API (map/unmap with `invlpg`) and per-address-space tables sharing the kernel half; verify the isolation and remap scenarios
- [ ] 4.8 Demand paging for lazy anonymous regions plus COW refcount groundwork; verify first-touch scenario
- [ ] 4.9 `kmalloc`/`kfree` with growth and double-free detection; verify the double-free scenario
- [ ] 4.10 Slab caches; verify object reuse requests no frames
- [ ] 4.11 100 000 random alloc/free stress with content checking; verify no corruption or leak, add to CI, tag `v0.3-memory`

## 5. Phase 4 — Multitasking

- [ ] 5.1 Write `test-phase4.sh` (ten threads × 1 000 000 under a mutex = 10 000 000, repeated 20 times); verify it fails before the feature
- [ ] 5.2 Thread structs with heap stacks and assembly context switch; verify two threads interleave output
- [ ] 5.3 Round-robin preemption on the timer with deferred re-entry; verify a spinning thread does not starve another
- [ ] 5.4 Thread exit and reclamation; verify stacks are freed (heap usage returns to baseline)
- [ ] 5.5 Spinlocks that save/restore interrupt state; verify no deadlock when the timer fires while held
- [ ] 5.6 Wait queues, sleep in ticks; verify the timed-sleep scenario
- [ ] 5.7 Mutex, semaphore, condition variable with misuse detection; verify the wrong-owner and condition-wait scenarios
- [ ] 5.8 MLFQ policy; verify the interactive-latency scenario
- [ ] 5.9 Stack guard check for kernel thread stacks (early warning for the silent-corruption trap); verify an overflow is reported
- [ ] 5.10 Phase 4 exit test passes 20 consecutive runs, add to CI, tag `v0.4-multitasking`

## 6. Phase 5 — User mode & syscalls

- [ ] 6.1 Write `test-phase5.sh` (user ELF prints and exits; malicious pointer rejected); verify it fails first
- [ ] 6.2 TSS with RSP0 and user GDT segments; verify a ring-3 `int3`/halt probe faults with CPL 3 reported
- [ ] 6.3 `syscall`/`sysret` MSR setup, kernel-stack switch, dispatch table, `write`/`exit`; verify the write-and-exit scenario with a hand-assembled user stub
- [ ] 6.4 User-pointer validation choke point with overflow check; verify the kernel-pointer, wrap and unmapped scenarios
- [ ] 6.5 ELF64 loader with segment permissions and rejection of bad images; verify the malformed-image scenario
- [ ] 6.6 Userspace build rules (separate linker script, freestanding libc stub, `make user`); verify a separately compiled ELF runs in ring 3
- [ ] 6.7 Process struct, `fork` (address-space copy, COW if 4.8 is done), `exec`, `exit`, `wait`, orphan/zombie handling; verify the fork-and-wait scenarios
- [ ] 6.8 Document the syscall ABI in `wiki/concepts/`; verify each register in the doc matches the entry code
- [ ] 6.9 Exit test passes, add to CI, tag `v0.5-userland`

## 7. Phase 6 — Storage & filesystem

- [ ] 7.1 Write `test-phase6.sh` (write, reboot, read back; kill QEMU mid-write then fsck); verify it fails first
- [ ] 7.2 PCI enumeration and virtio transport; verify the virtio-blk device is found with `-drive`
- [ ] 7.3 virtio-blk sector read/write with interrupt completion and "no disk" path; verify the sector round-trip and no-disk scenarios
- [ ] 7.4 Block cache with write-back and flush; verify the hit and flush scenarios
- [ ] 7.5 VFS with inode/dentry/file objects and path resolution; verify the two-filesystem and path-error scenarios with a RAM-backed filesystem
- [ ] 7.6 FAT32 read (LFN, directories); verify against a host-built image containing a known file
- [ ] 7.7 `dibfs` format tool (`mkdibfs` host utility) and mount: superblock, inode table, bitmap; verify mount of a freshly made image
- [ ] 7.8 `dibfs` write, unlink, mkdir, `fsync`; verify the reboot round-trip and fsync-then-kill scenarios
- [ ] 7.9 `fsck` for `dibfs`; verify repair after a killed mid-write run leaves no cross-linked or leaked blocks
- [ ] 7.10 Exit test passes, add to CI, tag `v0.6-storage`

## 8. Phase 7 — IPC & SMP

- [ ] 8.1 Write `test-phase7.sh` (`-smp 4`: mutex test = 10 000 000, throughput above single-core); verify it fails first
- [ ] 8.2 Pipes with blocking and broken-pipe handling; verify the 1 MiB producer/consumer scenario
- [ ] 8.3 Message queues and shared memory; verify the shared-page scenario
- [ ] 8.4 Signals with user-stack handler frames and `SIGKILL`; verify the handler and uncatchable-kill scenarios
- [ ] 8.5 ACPI RSDP/MADT parser; verify serial lists four CPUs with distinct APIC ids under `-smp 4`
- [ ] 8.6 INIT/SIPI AP trampoline into long mode; verify four CPUs online and `-smp 1` still boots
- [ ] 8.7 Per-CPU data via `GS` base, per-CPU run queues, work stealing; verify the identity and imbalance scenarios
- [ ] 8.8 IPIs and TLB shootdown; verify the unmap-while-another-CPU-runs scenario under load
- [ ] 8.9 IOAPIC routing from MADT, mask the PIC; verify keyboard and timer still work
- [ ] 8.10 Confirm QEMU runs vCPUs in parallel (`thread=multi` or KVM) and measure scaling; verify four-CPU run is faster than one, else record the limitation and assert correctness only
- [ ] 8.11 Exit test passes, add to CI, tag `v0.7-smp`

## 9. Phase 8 — Networking

- [ ] 9.1 Write `test-phase8.sh` (guest ping to `10.0.2.2`, `curl` via `hostfwd`); verify it fails first
- [ ] 9.2 virtio-net driver reusing the virtio transport; verify frame transmit and receive
- [ ] 9.3 Ethernet and ARP with cache; verify the ARP-reply scenario
- [ ] 9.4 IPv4 with checksum validation and ICMP echo; verify the ping and bad-checksum scenarios
- [ ] 9.5 UDP with port demultiplexing and ICMP port-unreachable; verify the echo scenario
- [ ] 9.6 TCP state machine, handshake, close; verify the connection-lifecycle scenario
- [ ] 9.7 TCP retransmission, sliding window, congestion control; verify the packet-loss scenario using QEMU `-netdev … ` loss or a test shim
- [ ] 9.8 Socket syscalls and descriptor integration; verify the listen/accept and port-in-use scenarios
- [ ] 9.9 Userspace HTTP server; verify `curl` from the Codespace shell returns the page
- [ ] 9.10 If `/dev/net/tun` is available, verify host→guest `ping` via TAP manually, otherwise record the limitation in the phase note; correct `ROADMAP.md` Phase 8 wording; tag `v0.8-network`

## 10. Phase 9 — Shell & userland

- [ ] 10.1 Write `test-phase9.sh` (`ls /bin | cat > out.txt`, reboot, `cat out.txt`); verify it fails first
- [ ] 10.2 Terminal line discipline (echo, backspace, line delivery); verify the backspace scenario
- [ ] 10.3 `dsh` read-eval loop with fork/exec/wait, `cd`, environment variables; verify the unknown-command scenario
- [ ] 10.4 Pipelines and redirection via `pipe` + `dup2`; verify the pipeline-with-redirection scenario
- [ ] 10.5 Process groups, background jobs, Ctrl-C to the foreground group; verify the interrupt scenario
- [ ] 10.6 Utilities `ls cat echo ps kill mkdir rm cp`; verify the file-lifecycle scenario
- [ ] 10.7 One-command disk image build (kernel, `/bin`, `dsh`); verify it boots to a prompt on serial
- [ ] 10.8 Exit test passes including persistence across reboot, add to CI, tag `v0.9-userland`

## 11. Phase 10 — Hardening (each item independently shippable)

- [ ] 11.1 Page-table W^X audit plus linker-script section permissions; verify the audit finds no W+X mapping
- [ ] 11.2 SMEP/SMAP enabling with sanctioned copy routines; verify a deliberate kernel access to user memory faults
- [ ] 11.3 Stack canaries and kernel stack guard pages; verify the overflow scenario
- [ ] 11.4 Module loader with exported symbol table; verify load/unload and unresolved-symbol scenarios
- [ ] 11.5 ACPI shutdown and reboot; verify QEMU exits cleanly without being killed
- [ ] 11.6 Sampling profiler with symbolized report; verify the hot-loop scenario
- [ ] 11.7 KASLR (or documented reduced-scope variant per design risk); verify differing base across two boots
- [ ] 11.8 Final review: every spec scenario has a test or a recorded reason it is manual; tag `v1.0`

## Workflow follow-up

- Archive this change once all groups are complete, or archive per-phase by splitting follow-up changes if the plan is revised.
