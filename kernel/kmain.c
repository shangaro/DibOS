#include <dibos/types.h>
#include <dibos/console.h>
#include <dibos/vga.h>

#define MULTIBOOT2_BOOTLOADER_MAGIC 0x36D76289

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

void kmain(u32 magic, u32 mb_info)
{
    console_init();
    banner();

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
    console_write("\n");

    console_write("[boot] kernel_end       : ");
    console_write_hex((u32)(uintptr_t)kernel_end);
    console_write("\n");

    vga_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    console_write("\n[boot] DIBOS_BOOT_OK\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);

    console_write("[boot] halting (no scheduler yet - that is Phase 4)\n");

    for (;;) {
        __asm__ volatile("hlt");
    }
}
