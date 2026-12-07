---
title: Phase 1 explained from zero
type: concept
tags: [dibos, concept, boot, beginner, phase-1]
portable: false
authored-by: agent
validated-by-learner: false
updated: 2026-12-07
---

# Phase 1 explained from zero

**Abstracted lesson:** a computer cannot run a program until something else has put that
program into memory and pointed the CPU at it, so starting a computer is a relay race of
ever-smarter programs, and the first lines of a kernel have to set up the bare minimum
the next layer assumes (here: a stack) before anything more can run.

New words are defined in [[glossary]]. Progress on this topic is tracked in
[[learning-state]]. The code described is in [[phase-01-boot]].

## 1. The picture to hold in your head

A computer has three kinds of parts that matter here:

- the **CPU**, which does steps one at a time;
- **RAM**, a huge numbered row of bytes holding the program and its data;
- **devices**: screen, keyboard, disk, serial port.

An **operating system** is the program in charge of all three. Phase 1 builds the
smallest possible version: a program the computer can *start*, that proves it is alive by
writing a line of text where we can read it.

## 2. The puzzle: who starts the first program?

A CPU only runs instructions already sitting in memory. So what loads the first program?
Another program. And what loaded *that*? Computers solve this with a relay race, where
each runner is just clever enough to fetch the next, larger one:

```
power on
  → firmware (built into the motherboard)       finds a disc/disk to boot
  → GRUB, the bootloader (on the ISO)           knows how to load kernels
  → our kernel                                  this is the part DibOS writes
```

In our tests, QEMU is the pretend computer and the `dibos.iso` file is the pretend disc.

## 3. Step by step through our code

### Step A. GRUB decides to trust our file
Files: `grub/grub.cfg`, top of `boot/multiboot2.asm`.

`grub.cfg` says "load `/boot/dibos.elf` using Multiboot2, then boot". GRUB will only do
that if the file *proves* it is a Multiboot2 kernel. The proof is a small header placed
in the **first 32 KiB** of the file:

| Field | Value | Meaning |
|---|---|---|
| magic | `0xE85250D6` | "I am a Multiboot2 kernel" |
| architecture | `0` | 32-bit PC |
| length | size of header | where it ends |
| checksum | whatever makes the four add up to zero | proves the header is not corrupted |

If any piece is wrong or missing, GRUB refuses to boot the file. The linker script
(`boot/linker.ld`) has to keep the header on purpose, as `KEEP()`, because nothing in the
program refers to it and the linker would otherwise delete it as dead weight. The
Makefile double-checks with `grub-file --is-x86-multiboot2`.

### Step B. GRUB puts the kernel in memory and jumps in
The linker script placed the kernel at **1 MiB** (`. = 1M`). Below that line the PC's
memory is already used by old hardware conventions (BIOS, screen memory), so kernels start
just above it.

GRUB then switches the CPU to **protected mode**, leaves two notes in registers
(`EAX` = proof GRUB started us, `EBX` = where a block of boot information lives), and
jumps to `_start`.

At this moment: **no stack we control, no paging, no libc, interrupts uncertain.** We
own nothing but the CPU and the bytes we were loaded as.

### Step C. `_start`: the first four things
File: `boot/multiboot2.asm`, near the bottom.

```
cli                  ; ignore interrupts: we have no handlers yet
mov esp, stack_top   ; point the stack pointer at memory we reserved
xor ebp, ebp         ; set the frame pointer to 0: "end of the call chain"
push ebx             ; hand kmain its two arguments...
push eax
call kmain           ; ...and run C
```

Why the stack first: **C cannot run without one.** Every function call stores a return
address on the stack; local variables live there. GRUB's stack position is unspecified, so we
reserve 16 KiB of our own (`resb 16384` in `.bss`) and aim `ESP` at its *top*, because the x86
stack grows toward lower addresses. Then `kmain` is called. If `kmain` ever returned,
the `hlt` loop after the `call` stops the machine.

### Step D. `kmain` brings up two outputs
File: `kernel/kmain.c` → `console_init()` → `vga_init()` and `serial_init()`.

- **Screen (VGA text mode).** The screen text area is just memory at `0xB8000`: 80×25 cells,
  two bytes each (character, colour). Writing text = writing bytes to that memory. This is
  **memory-mapped I/O**. Invisible in a Codespace, but on a real PC or a QEMU window it appears.
- **Serial (COM1).** The UART is reached through **ports**, using the `out` and `in`
  instructions. C has no syntax for those, so `include/dibos/io.h` wraps them in tiny inline
  assembly (`outb`, `inb`). `serial_init` sets the speed (divisor 3 → 38,400 baud) by flipping
  the DLAB bit, sets the data format, then runs a *loopback* test before trusting the port.
  This is the output that matters, because QEMU can capture it into a file.

`console_write` sends every character to both.

### Step E. Say it works, then stop
`kmain` prints a banner, shows the magic value GRUB gave it (checking it equals
`0x36D76289`), shows `kernel_end`, then prints **`DIBOS_BOOT_OK`** and loops on `hlt` forever.

## 4. How the test proves it

`make test` → `scripts/test-boot.sh`:

1. Start QEMU with no window, serial output redirected to a file.
2. Wait up to 25 seconds, then kill QEMU (the kernel never exits by itself).
3. Search the file for `DIBOS_BOOT_OK`.

**What it proves:** firmware → GRUB → header → entry → stack → C → serial all worked.
**What it does not prove:** that the screen showed anything, that the colours are right,
or that the kernel is *correct* beyond printing one phrase. A test only checks what it looks for.

## 5. Experiments: break it on purpose

Reading explains little until you have watched it fail. For each row, **write your
prediction first**, change one thing, run `make clean && make test`, and write down
what really happened. Undo with `git restore <file>`.

| # | Change | Predict: where does it fail, and what do you see? | What actually happened |
|---|---|---|---|
| E1 | Delete the `KEEP(` ... `)` wrapper in `boot/linker.ld` (keep the inner pattern) | Learner predicted: compile error | Result 2026-12-07: nothing failed (no `--gc-sections` in the Makefile). Adding that flag too made the `grub-file` check fail. See [[learning-state]] |
| E2 | Delete the `mov esp, stack_top` line in `boot/multiboot2.asm` | | |
| E3 | Add 1 to the checksum expression in `boot/multiboot2.asm` | | |
| E4 | In `kernel/serial.c` line 20 (the one commented `divisor 3`), change `0x03` to `0x01`. Leave line 22's `0x03` alone | | |
| E5 | **Add** a line to `kmain` such as `console_write("[boot] hello\n");` and see it in the test output | | |

E5 is the important one: it is the first time *you* make the kernel say something.
Record any surprise in [[learning-state]].

## 6. Check yourself

Answer out loud or in writing before looking at the answers below.

1. Why can't the kernel just call `printf`?
2. Why must a stack exist before `kmain` runs?
3. Why does writing to the screen need no special instruction, but serial does?
4. Why does the kernel load at 1 MiB and not at address 0?
5. What does the `DIBOS_BOOT_OK` test prove, and what is it unable to notice?
6. What goes wrong if `volatile` is left off the pointer used for the screen?

<details>
<summary>Answers (cover first)</summary>

1. `printf` is provided by the C standard library, which itself relies on an operating
   system underneath. A kernel *is* that system, so it is **freestanding**: it writes its own.
2. Calling a function pushes a return address and stores local variables on the stack.
   GRUB's stack is not guaranteed to be valid for us, so we reserve and aim one ourselves.
3. The screen is **memory-mapped**: an ordinary write to address `0xB8000`. The serial chip
   sits in the separate **port** address space, reachable only by `in`/`out`, which C has no
   syntax for.
4. The first megabyte is already occupied by legacy PC conventions (BIOS, screen memory, old
   tables). 1 MiB is the first conventional free space.
5. It proves the boot chain reached `kmain` and serial output works. It cannot notice a blank
   screen, wrong colours, or any bug that happens after the marker is printed.
6. The compiler may judge that nobody reads the written value and delete or reorder the write,
   so characters never appear, or appear out of order.
</details>

## Related

- [[x86-boot-chain]] · [[multiboot2-handshake]] · [[mmio-vs-port-io]] · [[freestanding-c]] (shorter, assume more background)
- [[glossary]]
- [[phase-01-boot]]
