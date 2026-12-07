# DibOS — instructions for AI agents

This repository is a from-scratch x86 operating system built as a computer-science
learning project, developed in GitHub Codespaces.

## Before doing anything

Read `wiki/protocols/boot-protocol.md`, then `wiki/00-START-HERE.md` for the active
phase, then `wiki/learning-state.md`. Load only the active phase note — do not read the
whole vault.

`ROADMAP.md` is the single source of truth for what gets built and in what order.
Cross-phase decisions (32→64-bit order, test harness, dependency order) are in
`openspec/changes/dibos-roadmap-specs/design.md`; read it before touching the toolchain,
test scripts or a phase boundary.

## The learner

The learner has **no prior computer-science experience**. Any term may be unknown.

- Define each term in plain words, with an everyday comparison, the first time it
  appears, and add it to `wiki/concepts/glossary.md`.
- Never write that the learner understands something. Only `wiki/learning-state.md`
  records that, and only on evidence of what the learner did.
- Prefer having the learner predict, change one line, run and report, over delivering the
  finished code. A passing build is not the goal; understanding is.

## Before finishing

Follow `wiki/protocols/wrap-up-protocol.md`. In particular: write the session log,
update the active phase note and `wiki/learning-state.md`, abstract any expensive lesson
into `wiki/concepts/`, and **commit and push** —
a Codespace is deleted after ~30 days idle, so unpushed work is lost work.

## Hard rules

- **This is a learning project. Explain, do not just deliver.** When writing kernel
  code, say why the approach is correct and what would break otherwise. Prefer the
  instructive solution over the clever one.
- **Never leave the build red.** `make test` must pass. It boots the ISO headlessly in
  QEMU and asserts `DIBOS_BOOT_OK` on the serial console.
- **No feature without an observable test.** In a kernel, "it seems to work" means
  "it corrupts memory somewhere else".
- **There is no display in a Codespace.** Serial (COM1) is the console. Every message
  must go to serial, not only VGA.
- **Do not skip ahead in the roadmap.** Each phase depends on the one before it.
- **No credentials or employer-specific material in this repo**, including `wiki/`.
  It is a personal, potentially public project.

## Build commands

```bash
make            # kernel ELF + bootable ISO
make run        # boot in QEMU, serial on stdio (Ctrl-A X quits)
make test       # headless boot assertion — this is what CI runs
make debug      # QEMU frozen at reset, gdbstub on :1234
make info       # which toolchain is active
make toolchain  # build the i686-elf cross-compiler (~30-45 min, one time)
```

## Code conventions

- C11 freestanding, `-Wall -Wextra -Werror`. Warnings are build failures.
- Kernel headers in `include/dibos/`, included as `<dibos/foo.h>`.
- Assembly is NASM, `-f elf32`.
- Comment *why*, not *what*. Explain the hardware contract or the invariant being
  upheld; do not narrate the code.
