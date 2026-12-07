---
title: Glossary (plain language)
type: glossary
tags: [dibos, glossary, beginner]
authored-by: agent
validated-by-learner: false
updated: 2026-12-07
---

# Glossary (plain language)

Every term here assumes **no prior computer-science knowledge**. If a definition uses a
word you do not know, that is a bug in this note: add the missing word below.

**Rule for agents:** the first time a session uses a term that is not here, define it
here before moving on. Each entry says what the thing *is*, then *In DibOS:* where you
can see it. See [[learning-state]] for which of these the learner has actually worked
with, as opposed to merely been shown.

Sections: [The machine](#the-machine) · [Booting](#booting) · [CPU modes and memory](#cpu-modes-and-memory) ·
[Talking to devices](#talking-to-devices) · [Building the program](#building-the-program) ·
[C and assembly](#c-and-assembly) · [Tools and workflow](#tools-and-workflow)

---

## The machine

**bit** — one switch that is either 0 or 1. Everything in a computer is made of bits.

**byte** — 8 bits together. It can hold 256 different values (0 to 255). Text, programs
and pictures are all just long lists of bytes.
*In DibOS:* `u8` is one byte, `u16` two bytes, `u32` four bytes (the number is the bit count).

**hexadecimal (hex), the `0x` prefix** — writing numbers in base 16: the digits are
0–9 then A–F (A = 10 … F = 15). Programmers use it because one hex digit is exactly 4
bits, so two hex digits are exactly one byte. `0x` only means "this number is in hex".
`0xB8000` is 753,664 in everyday numbers.
*In DibOS:* addresses and magic numbers are written in hex.

**KiB, MiB, GiB** — sizes counted in powers of two. 1 KiB = 1,024 bytes; 1 MiB = 1,024
KiB (1,048,576 bytes, or `0x100000` in hex); 1 GiB = 1,024 MiB.
*In DibOS:* the boot stack is 16 KiB; the kernel loads at 1 MiB.

**CPU (processor)** — the chip that actually runs programs. It does one tiny step at a
time (add two numbers, copy a value, jump somewhere else) but billions of steps a second.

**instruction / machine code** — one tiny step the CPU understands. Machine code is a
program written as the raw bytes of those instructions; it is the only thing a CPU can run.

**register** — a small named storage slot *inside* the CPU, far faster than RAM. A
32-bit x86 CPU has a handful of general ones named `EAX`, `EBX`, `ECX`, `EDX`, `ESI`,
`EDI`, plus two with special jobs: `ESP` and `EBP` (see **stack**).
*In DibOS:* GRUB leaves a value in `EAX` and `EBX` for the kernel to read.

**RAM (memory)** — a huge numbered row of bytes the CPU can read and write. Contents are
lost when power goes off.

**address** — the number that names one byte in memory ("byte number 753,664").

**pointer** — a variable whose value is an address. A pointer *points at* where
something lives rather than holding the thing itself.

**device / hardware** — anything that is not the CPU or RAM: screen, keyboard, disk,
network card, serial port. The CPU controls them by reading and writing special locations
(see **I/O**).

**kernel** — the core program of an operating system. It is the only program allowed to
control the hardware directly; every other program must ask it. Memory, scheduling,
files and networking all live here.

**operating system (OS)** — the kernel plus the programs that ship with it (a shell,
file tools, and so on). *In DibOS:* so far there is only a tiny kernel.

**interrupt** — a "stop what you are doing" signal sent to the CPU by a device (a key was
pressed, a timer ticked) or by the CPU itself (you divided by zero). The CPU pauses,
runs a small function called a *handler*, then carries on. *In DibOS:* turned off
(`cli`) in Phase 1; Phase 2 builds the machinery.

---

## Booting

**firmware (BIOS / UEFI)** — a program stored on the motherboard that runs first when
power comes on. It checks the hardware and looks for something to boot from.

**boot / boot chain** — "boot" is the start-up sequence. It is a *chain* because each
program is just smart enough to load the next, bigger one: firmware → bootloader →
kernel.

**bootloader (GRUB)** — a small program that loads a kernel from disk into memory and
starts it. GRUB is the standard one. *In DibOS:* `grub/grub.cfg` tells it which file to load.

**Multiboot2** — an agreement between bootloaders and kernels. The kernel includes a
small header saying "I follow Multiboot2"; the bootloader then hands over a standard
set of information (where memory is, and so on) and starts the kernel in a known state.
*In DibOS:* the header is at the top of `boot/multiboot2.asm`.

**magic number** — a fixed, recognisable value used as an ID tag. GRUB looks for
`0xE85250D6` to recognise a Multiboot2 kernel; GRUB then puts `0x36D76289` in `EAX` to
tell the kernel "I am a Multiboot2 bootloader".

**checksum** — a number calculated from other numbers so a mistake can be detected. The
Multiboot2 header's four fields must add up to 0, counting in a way that wraps around
at 2³² (like a car odometer rolling over). If they do not, GRUB refuses the kernel.

**entry point (`_start`)** — the first instruction of the kernel that runs. The linker
script names it with `ENTRY(_start)`.

**ISO** — a single file that is an exact copy of a CD-ROM. `make` builds `dibos.iso`
containing GRUB and the kernel; QEMU treats it as a disc to boot.

**emulator / virtual machine (QEMU)** — software that pretends to be a whole computer,
so the kernel can be tested without risking real hardware. *In DibOS:* `qemu-system-i386`
is a pretend 32-bit PC.

**headless** — running without any visible window. Codespaces have no screen, so tests
run `-display none`.

---

## CPU modes and memory

**real mode / protected mode / long mode** — three ways an x86 CPU can operate.
*Real mode*: 16-bit, can only reach 1 MiB of memory, no protection; every x86 CPU
starts here because the first PC (1981) worked this way and compatibility was kept.
*Protected mode*: 32-bit, reaches 4 GiB, has safety features. *Long mode*: 64-bit.
*In DibOS:* GRUB has already switched to protected mode before our code runs; Phase 2
ends with our own switch to long mode.

**32-bit / 64-bit** — how big the numbers are that the CPU handles in one go. Addresses
are numbers too, so 32 bits can name 2³² bytes (4 GiB) of memory; 64 bits can name vastly more.

**paging** — a CPU feature that makes the addresses programs use ("virtual") different
from the real positions in RAM ("physical"), using lookup tables the kernel maintains.
It lets every program believe it owns all of memory. *In DibOS:* off in Phase 1, so every
address means the real RAM position. Phase 3.

**stack** — a piece of memory used as scratch space by function calls: return address,
arguments, local variables. It works last-in-first-out (like a pile of plates). On x86 it
starts at a high address and **grows downward**, which is why the boot code sets `ESP` to
the *top* of the reserved area.

**stack pointer (`ESP`) and frame pointer (`EBP`)** — two registers. `ESP` always holds
the address of the current top of the stack. `EBP` marks the start of the current
function's slice of the stack; following the saved `EBP`s from function to function gives
a *backtrace* (the list of who-called-whom shown in a crash report).

**function call / calling convention (cdecl)** — a calling convention is the agreed
rule for how a caller hands arguments to a function. In cdecl the caller pushes
arguments onto the stack **last argument first**. *In DibOS:* `_start` pushes `ebx`
then `eax` so that `kmain(magic, mb_info)` sees them in the right order.

**triple fault** — the CPU hits an error, fails to handle it, fails to handle *that*,
and gives up by resetting. On a virtual machine this looks like a silent reboot.
*In DibOS:* a Phase 2 hazard; not yet encountered.

---

## Talking to devices

**I/O (input/output)** — the CPU communicating with a device.

**memory-mapped I/O (MMIO)** — a device's controls are made to look like ordinary memory
addresses; writing to the address talks to the device. *In DibOS:* the screen text area at
`0xB8000`.

**port-mapped I/O** — a second, separate set of 65,536 numbered "doorbells" (ports)
reached only by the special instructions `in` and `out`. C has no way to write this, so
DibOS wraps the instructions in `outb`/`inb`. *In DibOS:* the serial port.

**VGA text mode** — the old PC screen mode that shows a grid of 80 columns × 25 rows of
characters. Each grid cell is two bytes in memory: one for the character, one for its colours.

**serial port / UART / COM1** — a simple wire that sends data one bit at a time. The UART
is the chip that does it; COM1 is the name of the first one. A "16550" is a specific
UART model. QEMU can redirect the bytes to a file or terminal, which is how DibOS
"speaks" in a Codespace.

**baud** — serial speed in bits per second. Both ends must agree. DibOS uses 38,400.

**baud divisor** — the 16550 runs at 115,200 divided by a number you give it. Divisor 3
gives 38,400.

**DLAB** — one bit in the UART's line-control register. While it is 1, two of the
UART's registers change meaning so you can write the divisor. It must be turned back to 0
afterwards or normal data transfer is blocked.

**loopback** — a UART test mode that feeds anything sent straight back as received.
DibOS sends `0xAE` and checks it returns, to prove the UART exists.

**polling** — repeatedly asking "are you ready yet?" in a loop, instead of being told by an
interrupt. *In DibOS:* `serial_putc` spins until the UART can accept the next byte.

---

## Building the program

**compiler (GCC)** — a program that turns C source code into machine code.

**assembler (NASM)** — like a compiler, but for assembly language: it turns readable
instruction names into machine code one-for-one.

**toolchain** — the set of build programs used together: compiler, assembler, linker.

**cross-compiler** — a compiler that runs on one kind of system but produces programs
for a different one. `i686-elf-gcc` runs on Linux but produces code for a bare 32-bit PC
with no Linux underneath. *In DibOS:* `make toolchain` builds it; until then the Makefile
falls back to `gcc -m32`, which is the Linux compiler asked to behave.

**hosted vs freestanding** — a *hosted* program runs on top of an OS and may use the
standard library (`printf`, `malloc`). A *freestanding* program has nothing underneath.
A kernel must be freestanding: it is what provides those things for everyone else.
*In DibOS:* the `-ffreestanding -nostdlib` compiler flags.

**libc (C standard library)** — the ready-made functions (`printf`, `strlen`…) that come
with C on a normal OS. DibOS has none; it must write what it needs.

**SSE** — extra CPU instructions for fast arithmetic on several numbers at once. The
compiler happily uses them for ordinary code unless told not to, but the CPU refuses them
until an OS has set them up, so the kernel builds with `-mno-sse`.

**red zone** — in 64-bit code, a rule letting a function use 128 bytes *below* the
stack pointer without claiming them. An interrupt would overwrite those bytes, so kernels
disable it with `-mno-red-zone`. It does not exist in 32-bit; the flag is there for the
later switch.

**object file (`.o`)** — the compiled form of one source file, not yet a complete program.

**linker** — the tool that joins object files into one program and decides where each piece
sits in memory. **Linker script (`boot/linker.ld`)** is the instruction file it follows.

**linker garbage collection** — the linker may throw away pieces nothing refers to, to
save space. GRUB reads the Multiboot header from outside the program, so the linker thinks
nothing uses it; `KEEP(...)` in the script says "never throw this away".

**ELF** — the file format Linux uses for programs, and DibOS uses for the kernel. It lists
the program's pieces (sections), where each should be loaded, and the entry point.

**section (`.text`, `.rodata`, `.data`, `.bss`)** — a named piece of the program.
`.text` = the machine code. `.rodata` = constants that never change. `.data` = variables
that start with a non-zero value. `.bss` = variables that start at zero; the file stores
only their *size*, and the memory is cleared at load time, so they cost no disk space.
*In DibOS:* the boot stack is reserved in `.bss`.

**`kernel_end`** — a name the linker script creates for the address just past the end of
the kernel in memory. Phase 3 needs it so the memory manager never hands out RAM the kernel
is using.

---

## C and assembly

**assembly language** — human-readable machine instructions (`mov esp, stack_top`).
Needed where C cannot express what the CPU must do, such as setting the stack pointer.

**`cli` / `hlt`** — `cli` tells the CPU to ignore interrupts. `hlt` puts it to sleep until
one arrives. Together, `cli; hlt` in a loop means "stop forever".

**inline assembly** — assembly written inside a C file (`__asm__ volatile(...)`) for the
few instructions C has no syntax for, such as `outb`.

**`volatile`** — a C keyword telling the compiler "this access has an effect you cannot
see; do not remove it and do not reorder it". Without it the compiler may delete a write
to a device because nothing in the program reads it back.

**header file (`.h`)** — a file that lists names (functions, types) so other `.c` files can
use them without seeing their code. *In DibOS:* the `include/dibos/` folder.

**`extern`** — "this name exists, but is defined somewhere else; the linker will connect it".

---

## Tools and workflow

**Makefile / `make`** — a recipe file listing how to build things; `make test` follows the
recipe named `test`.

**test marker** — a known phrase the kernel prints when it works; the test script just
searches the output for it. *In DibOS:* `DIBOS_BOOT_OK`.

**timeout** — a limit on how long a command may run before it is killed. The Phase 1 test
*expects* the timeout to fire, because the kernel never exits.

**CI (continuous integration)** — a server that automatically builds and tests the project
every time code is pushed. *In DibOS:* GitHub Actions, `.github/workflows/ci.yml`.

**Codespace / devcontainer** — a Codespace is a computer in the cloud that you use
through your editor. A *devcontainer* file describes how to set it up. It is deleted
after about 30 days idle, which is why unpushed work is lost.

**git, commit, push** — git records the history of a project. A *commit* is one saved
snapshot with a message. *Pushing* uploads commits to the remote copy (GitHub) so they
survive if your own computer or Codespace disappears.
