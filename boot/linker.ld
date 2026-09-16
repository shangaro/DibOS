/* DibOS kernel link script.
 *
 * 1 MiB is the conventional load address: everything below it on x86 is carved up
 * by real-mode IVT, BDA, VGA memory and BIOS ROM, so it is not ours to use.
 *
 * The Multiboot2 header must appear in the first 32 KiB of the file and be 8-byte
 * aligned, which is why .boot is placed before .text and KEEP()-ed against GC.
 */

ENTRY(_start)

SECTIONS
{
    . = 1M;

    .boot BLOCK(8) : ALIGN(8)
    {
        KEEP(*(.multiboot_header))
    }

    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.text)
        *(.text.*)
    }

    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)
        *(.rodata.*)
    }

    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)
        *(.data.*)
    }

    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
        *(.bss.*)
    }

    /* Exported so the physical memory manager in Phase 3 knows where the kernel ends. */
    kernel_end = .;

    /DISCARD/ :
    {
        *(.comment)
        *(.eh_frame)
        *(.note.*)
    }
}
