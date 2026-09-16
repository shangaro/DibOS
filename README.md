# DibOS

A hobby operating system for x86, written from scratch to learn computer science
fundamentals and advanced systems concepts — boot, memory, scheduling, syscalls,
filesystems, concurrency and networking — by building them rather than reading about them.

Developed entirely in **GitHub Codespaces**. No display required: DibOS talks over
a serial console.

```
  ####  #  #   #  #### ####
  #  #  #  ##  #  #  # #
  #  #  #  # # #  #  # ####
  ####  #  #  ##  #### ####   v0.1  "it boots"
```

## Status

| Phase | Milestone | State |
|-------|-----------|-------|
| 0 | Codespace + toolchain | done |
| 1 | Multiboot2 boot, VGA + serial console | done |
| 2 | GDT, IDT, interrupts, long mode | next |
| 3 | Physical + virtual memory, paging, heap | |
| 4 | Preemptive multitasking, scheduler, locks | |
| 5 | User mode, syscalls, ELF loader | |
| 6 | Disk driver, VFS, filesystem | |
| 7 | IPC, signals, SMP | |
| 8 | Network stack (Ethernet → TCP) | |
| 9 | Shell + userland | |
| 10 | Modules, ACPI, hardening | |

Full detail: [ROADMAP.md](ROADMAP.md)

## Quick start

Open this repo in a Codespace, then:

```bash
make            # build kernel ELF + bootable ISO
make run        # boot in QEMU; serial console on your terminal (Ctrl-A X to quit)
make test       # headless boot assertion (what CI runs)
make info       # which toolchain is active
```

Expected serial output:

```
[boot] DibOS kernel entered
[boot] bootloader magic : 0x36D76289  (multiboot2 OK)
[boot] multiboot info   : 0x0009xxxx
[boot] kernel_end       : 0x0010xxxx
[boot] DIBOS_BOOT_OK
```

### Cross-compiler

The build works immediately using `gcc -m32 -ffreestanding`. That is a *fallback*.
A proper `i686-elf` cross-compiler removes any chance of the host toolchain
assuming a libc, dynamic loader or red zone:

```bash
make toolchain   # ~30-45 min, one time, installs to /opt/cross
```

The Makefile picks it up automatically once present.

### Debugging

```bash
make debug       # terminal 1 — QEMU frozen at reset, gdbstub on :1234
make gdb         # terminal 2 — attaches, breaks at kmain
```

## Layout

```
.devcontainer/   Codespace image: gcc, nasm, qemu, grub, xorriso, gdb
boot/            Multiboot2 header, entry stub, linker script
kernel/          Kernel C sources
include/dibos/   Kernel headers
grub/            GRUB menu config baked into the ISO
scripts/         Toolchain build, boot test, Codespace postcreate
wiki/            Obsidian vault — the durable learning memory (see below)
.github/         CI: builds the ISO and asserts it boots
```

## The wiki is the point

`wiki/` is a real Obsidian vault committed into this repo. Codespaces are
ephemeral — they are deleted after ~30 days idle — so **git is the only durable
storage**, and notes that live in the repo survive alongside the code they explain.

- Open `wiki/` directly as a vault in Obsidian after cloning.
- Start at `wiki/00-START-HERE.md`.
- Every phase gets a note; every hard-won debugging lesson gets a concept note.

Rule of thumb: if it cost you more than an hour to figure out, it belongs in the wiki.

## References

- OSDev Wiki — <https://wiki.osdev.org>
- *Operating Systems: Three Easy Pieces* (OSTEP) — <https://pages.cs.wisc.edu/~remzi/OSTEP/>
- MIT xv6 — <https://pdos.csail.mit.edu/6.828/>
- Intel SDM Vol. 3 (System Programming Guide)
- `geomtech/alos` — a comparable from-scratch learning kernel

## License

MIT
