---
title: The Multiboot2 Handshake
type: concept
tags: [dibos, concept, boot, multiboot2, linker]
portable: true
updated: 2026-09-16
---

# The Multiboot2 Handshake

**Abstracted lesson:** when a contract is validated by scanning a *file* rather than by
calling a *function*, the linker is part of the contract — and linkers delete things.

## The mechanism

Multiboot2 is an agreement between a bootloader and a kernel, and it is enforced by
byte-scanning, not by symbols:

1. The kernel embeds a header: magic `0xE85250D6`, architecture, header length, and a
   checksum such that all four u32 fields sum to zero modulo 2³².
2. The header must sit within the first **32 KiB** of the file and be **8-byte aligned**.
3. GRUB scans the image for that magic. If it is absent, misaligned, too late in the
   file, or the checksum is wrong, GRUB refuses the image — usually with an unhelpful
   message.
4. On success GRUB hands over in 32-bit protected mode, paging off, with `EAX =
   0x36D76289` and `EBX` pointing at the boot information structure.

## The invariant

The header is referenced by **nothing**. No symbol points at it, no code calls it.
That makes it dead data to the linker, which will discard it under section garbage
collection and leave you with an image GRUB silently rejects.

```ld
.boot BLOCK(8) : ALIGN(8)
{
    KEEP(*(.multiboot_header))   /* KEEP is the whole point */
}
```

It must also be placed *before* `.text` so it lands inside the 32 KiB window.

**Verified 2026-12-07 (experiment E1):** the discarding only happens when the linker is
asked to garbage-collect (`--gc-sections`). DibOS's Makefile does not pass that flag, so
removing `KEEP` changes nothing today; adding the flag *and* removing `KEEP` makes the
`grub-file` check fail. `KEEP` is insurance for when someone enables section GC later,
for example with `-ffunction-sections`, which is common in size-optimised kernels.

## How to diagnose it in one command

```bash
grub-file --is-x86-multiboot2 build/dibos.elf && echo OK
```

Wire this into the build so a broken header fails at link time, not at boot time.
Verified in DibOS `Makefile`, the `$(KERNEL)` rule.

## Where else this bites

The same class of bug appears with ELF notes, `__attribute__((used))` on
constructor-table entries, `--gc-sections` removing ISR tables, and linker-script
symbols that exist only to be found by an external scanner. Whenever something
external reads your binary's bytes, assume the toolchain will optimise it away.

## Related

- [[x86-boot-chain]]
- [[phase-01-boot]]
