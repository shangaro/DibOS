#include <dibos/vga.h>
#include <dibos/io.h>

/* VGA text mode is a memory-mapped 80x25 grid at 0xB8000. Each cell is two bytes:
 * the low byte is the code point, the high byte packs background<<4 | foreground. */
#define VGA_MEMORY ((volatile u16 *)0xB8000)
#define VGA_WIDTH  80
#define VGA_HEIGHT 25

static size_t cursor_row;
static size_t cursor_col;
static u8     color_attr;

static inline u16 vga_entry(char c, u8 attr)
{
    return (u16)c | ((u16)attr << 8);
}

static void vga_scroll(void)
{
    for (size_t row = 1; row < VGA_HEIGHT; row++) {
        for (size_t col = 0; col < VGA_WIDTH; col++) {
            VGA_MEMORY[(row - 1) * VGA_WIDTH + col] = VGA_MEMORY[row * VGA_WIDTH + col];
        }
    }
    for (size_t col = 0; col < VGA_WIDTH; col++) {
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + col] = vga_entry(' ', color_attr);
    }
    cursor_row = VGA_HEIGHT - 1;
}

static void vga_update_cursor(void)
{
    u16 pos = (u16)(cursor_row * VGA_WIDTH + cursor_col);
    outb(0x3D4, 0x0F);
    outb(0x3D5, (u8)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (u8)((pos >> 8) & 0xFF));
}

void vga_set_color(enum vga_color fg, enum vga_color bg)
{
    color_attr = (u8)(fg | (bg << 4));
}

void vga_init(void)
{
    cursor_row = 0;
    cursor_col = 0;
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);

    for (size_t i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_MEMORY[i] = vga_entry(' ', color_attr);
    }
    vga_update_cursor();
}

void vga_putc(char c)
{
    if (c == '\n') {
        cursor_col = 0;
        cursor_row++;
    } else if (c == '\r') {
        cursor_col = 0;
    } else if (c == '\t') {
        cursor_col = (cursor_col + 4) & ~3u;
    } else {
        VGA_MEMORY[cursor_row * VGA_WIDTH + cursor_col] = vga_entry(c, color_attr);
        cursor_col++;
    }

    if (cursor_col >= VGA_WIDTH) {
        cursor_col = 0;
        cursor_row++;
    }
    if (cursor_row >= VGA_HEIGHT) {
        vga_scroll();
    }
    vga_update_cursor();
}

void vga_write(const char *s)
{
    while (*s) {
        vga_putc(*s++);
    }
}
