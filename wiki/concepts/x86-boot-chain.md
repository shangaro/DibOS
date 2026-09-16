---
title: The x86 Boot Chain
type: concept
tags: [dibos, concept, boot, x86]
portable: true
updated: 2026-09-16
---

# The x86 Boot Chain

**Abstracted lesson:** x86 boots through a chain of increasingly capable environments,
and each link exists to undo a limitation of the previous one. Knowing *which* link you
are standing on tells you exactly which instructions and how much memory you may use.

## The mechanism

```
power on
  → CPU starts in 16-bit real mode at 0xFFFFFFF0
  → BIOS/UEFI firmware initialises hardware
  → firmware loads a bootloader (GRUB) from the boot medium
  → GRUB switches to 32-bit protected mode, loads the kernel ELF at 1 MiB
  → GRUB jumps to the kernel entry point
  → kernel builds page tables and switches to 64-bit long mode
```

| Mode | Address space | Notes |
|---|---|---|
| Real | 1 MiB, `segment:offset` | 16-bit, no protection, BIOS callable |
| Protected | 4 GiB | 32-bit, segmentation + optional paging, rings |
| Long | 256 TiB (48-bit VA) | 64-bit, paging **mandatory**, segmentation vestigial |

## The invariant

Below 1 MiB is not yours. That region is carved up by the real-mode interrupt vector
table, the BIOS data area, VGA memory at `0xB8000` and BIOS ROM. This is why kernels
conventionally load at 1 MiB, as `boot/linker.ld` does.

## How to diagnose it in one command

```bash
qemu-system-i386 -cdrom build/dibos.iso -d int,cpu_reset -display none -serial stdio
```

`cpu_reset` output is how you see a triple fault instead of just watching QEMU reboot.

## Where else this bites

Every architecture has this shape — AArch64 has EL3→EL2→EL1, RISC-V has M→S→U mode.
The specific names are x86 trivia; the pattern of progressive privilege reduction
during boot is universal.

## Related

- [[multiboot2-handshake]]
- [[phase-01-boot]]
- [[phase-02-interrupts]]
