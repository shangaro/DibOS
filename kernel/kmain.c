#include <dibos/types.h>
#include <dibos/console.h>
#include <dibos/vga.h>
#include <dibos/gdt.h>
#include <dibos/idt.h>
#include <dibos/isr.h>
#include <dibos/pic.h>
#include <dibos/pit.h>
#include <dibos/keyboard.h>
#include <dibos/panic.h>

#define MULTIBOOT2_BOOTLOADER_MAGIC 0x36D76289

/* ---------------------------------------------------------------------------
 * PHASE 2 GATE
 *
 * Flip to 1 only after gdt_init(), idt_init() and pic_remap() actually work.
 *
 * Executing STI while the IDT is still empty is not a soft failure. The first
 * timer tick finds no handler -> fault; no handler for that fault -> double
 * fault; no handler for that -> triple fault -> the CPU resets. QEMU simply
 * reboots and tells you nothing. Leaving this at 0 keeps the kernel bootable
 * and CI green while you work through the tasks.
 * ------------------------------------------------------------------------ */
#define DIBOS_INTERRUPTS_READY 0

/* Provided by the linker script; marks the first byte past the kernel image. */
extern u8 kernel_end[];

static void banner(void)
{
    vga_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    console_write("\n");
    console_write("  ####  #  #   #  #### ####\n");
    console_write("  #  #  #  ##  #  #  # #\n");
    console_write("  #  #  #  # # #  #  # ####\n");
    console_write("  ####  #  #  ##  #### ####   v0.1  \"it boots\"\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    console_write("\n");
}

static void report_boot_state(u32 magic, u32 mb_info)
{
    console_write("[boot] DibOS kernel entered\n");

    console_write("[boot] bootloader magic : ");
    console_write_hex(magic);
    if (magic == MULTIBOOT2_BOOTLOADER_MAGIC) {
        console_write("  (multiboot2 OK)\n");
    } else {
        vga_set_color(VGA_LIGHT_RED, VGA_BLACK);
        console_write("  (UNEXPECTED - not multiboot2!)\n");
        vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
    }

    console_write("[boot] multiboot info   : ");
    console_write_hex(mb_info);
    console_write("\n[boot] kernel_end       : ");
    console_write_hex((u32)(uintptr_t)kernel_end);
    console_write("\n");
}

#if DIBOS_INTERRUPTS_READY
/* The Phase 2 exit criterion, written as executable code.
 *
 * Note it is a DIVIDE ERROR, not a page fault: paging is still off until
 * Phase 3, and with no page tables there is no such thing as an unmapped
 * address -- a wild pointer write just goes to that physical address and
 * faults nothing. #DE needs no memory management to occur, which makes it the
 * right probe for this phase. Page-fault testing arrives with paging.
 *
 * volatile + file scope keeps the compiler from constant-folding the division
 * and turning the test into a compile-time diagnostic instead of a runtime one.
 */
static volatile u32 zero_divisor = 0;

static void provoke_divide_error(void)
{
    console_write("\n[test] dividing by zero ...\n");
    volatile u32 result = 42u / zero_divisor;
    (void)result;
    panic("divide error was never delivered - check idt_init()");
}
#endif

void kmain(u32 magic, u32 mb_info)
{
    console_init();
    banner();
    report_boot_state(magic, mb_info);

    /* Order is load-bearing:
     *   GDT first -- IDT gates reference GDT_KERNEL_CODE, so the GDT must
     *                already be installed or every gate points into nothing
     *   IDT next  -- the PIC needs somewhere to deliver interrupts to
     *   PIC after -- moves IRQ 0-15 clear of the CPU exception vectors
     *   devices   -- each unmasks its own IRQ line, so they must come last
     */
    console_write("\n[boot] phase 2 subsystems:\n");
    gdt_init();
    idt_init();
    isr_install();
    pic_remap(IRQ_BASE, IRQ_BASE + 8);
    pit_init(100);
    keyboard_init();

#if DIBOS_INTERRUPTS_READY
    __asm__ volatile("sti");
    console_write("[boot] interrupts enabled\n");
    console_write("[boot] DIBOS_PHASE2_OK\n");
    provoke_divide_error();
#else
    console_write("[boot] interrupts still disabled -- set "
                  "DIBOS_INTERRUPTS_READY=1 in kernel/kmain.c when ready\n");
#endif

    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    console_write("\n[boot] DIBOS_BOOT_OK\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);

    console_write("[boot] halting (no scheduler yet - that is Phase 4)\n");

    for (;;) {
        __asm__ volatile("hlt");
    }
}
