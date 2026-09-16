---
title: "ADR-0002: GRUB2 + Multiboot2 with a 32-bit entry, not Limine"
type: decision
status: accepted
date: 2026-09-16
tags: [dibos, decision, boot, multiboot2, grub, limine]
---

# ADR-0002: GRUB2 + Multiboot2 with a 32-bit entry, not Limine

## Context

A hobby kernel needs a bootloader. The realistic options:

- **Limine** — modern, hands the kernel a 64-bit long-mode environment with paging
  already configured. Less code to write. Must be fetched at build time.
- **GRUB2 + Multiboot2** — the long-standing standard. Available as Debian packages
  (`grub-pc-bin`, `xorriso`), so the devcontainer builds with no network fetch. Hands
  over in 32-bit protected mode with paging **off**.
- **Custom bootloader** — maximum learning, but weeks spent in real mode before the
  kernel exists at all.

## Decision

GRUB2 with a Multiboot2 header, entering in 32-bit protected mode. The switch to long
mode is written by hand in Phase 2.

## Rationale

The thing Limine does for you — building PML4 tables, setting `CR4.PAE` and
`EFER.LME`, enabling paging, far-jumping into a 64-bit code segment — is precisely the
material Phase 2 exists to teach. Automating it would remove the lesson and leave a
gap that resurfaces in Phase 3 when page tables have to be understood anyway.

Writing a bootloader from scratch is the opposite error: real-mode BIOS calls and the
A20 line are historical trivia, not operating-system concepts.

GRUB also wins on the practical axis: apt-installable, so the devcontainer image is
self-contained and CI does not depend on an external download staying available.

## Consequences

- Phase 2 carries extra work: the mode switch is hand-written.
- Triple faults during that switch are hard to debug. Mitigation: `qemu -d int,cpu_reset`.
- ISO builds need `grub-mkrescue` + `xorriso` + `mtools` — all in the devcontainer.
- `grub-file --is-x86-multiboot2` gives a cheap link-time correctness check, wired
  into the `Makefile`. See [[multiboot2-handshake]].

## Revisit if

Porting to UEFI-only hardware, or to AArch64/RISC-V where Multiboot2 does not apply.
Limine becomes the better answer there.
