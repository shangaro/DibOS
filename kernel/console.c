#include <dibos/console.h>
#include <dibos/vga.h>
#include <dibos/serial.h>

static bool serial_ok;

void console_init(void)
{
    vga_init();
    serial_ok = serial_init(SERIAL_COM1);
}

void console_write(const char *s)
{
    vga_write(s);
    if (serial_ok) {
        serial_write(s);
    }
}

static void console_putc(char c)
{
    vga_putc(c);
    if (serial_ok) {
        serial_putc(c);
    }
}

void console_write_hex(u32 value)
{
    static const char digits[] = "0123456789ABCDEF";
    console_write("0x");
    for (int shift = 28; shift >= 0; shift -= 4) {
        console_putc(digits[(value >> shift) & 0xF]);
    }
}

void console_write_dec(u32 value)
{
    char buf[11];
    int  i = 0;

    if (value == 0) {
        console_putc('0');
        return;
    }
    while (value > 0) {
        buf[i++] = (char)('0' + (value % 10));
        value /= 10;
    }
    while (i-- > 0) {
        console_putc(buf[i]);
    }
}
