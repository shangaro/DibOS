#include <dibos/serial.h>
#include <dibos/io.h>

/* 16550 UART register offsets from the port base. */
#define REG_DATA        0   /* RBR/THR when DLAB=0, divisor low when DLAB=1 */
#define REG_INT_ENABLE  1   /* divisor high when DLAB=1 */
#define REG_FIFO_CTRL   2
#define REG_LINE_CTRL   3
#define REG_MODEM_CTRL  4
#define REG_LINE_STATUS 5

#define LSR_THR_EMPTY   0x20

static u16 serial_port;

bool serial_init(u16 port)
{
    outb(port + REG_INT_ENABLE, 0x00);   /* no interrupts; Phase 1 is polled I/O */
    outb(port + REG_LINE_CTRL,  0x80);   /* DLAB=1: next two writes set the baud divisor */
    outb(port + REG_DATA,       0x03);   /* divisor 3 -> 115200/3 = 38400 baud */
    outb(port + REG_INT_ENABLE, 0x00);
    outb(port + REG_LINE_CTRL,  0x03);   /* DLAB=0, 8 data bits, no parity, 1 stop bit */
    outb(port + REG_FIFO_CTRL,  0xC7);   /* enable + clear FIFOs, 14-byte trigger */
    outb(port + REG_MODEM_CTRL, 0x1E);   /* loopback on, for the self-test below */

    /* Self-test: in loopback the UART must hand back exactly what we sent.
     * If it does not, there is no usable COM1 and callers should not rely on it. */
    outb(port + REG_DATA, 0xAE);
    if (inb(port + REG_DATA) != 0xAE) {
        return false;
    }

    outb(port + REG_MODEM_CTRL, 0x0F);   /* loopback off, IRQs + OUT2 enabled */
    serial_port = port;
    return true;
}

static bool serial_tx_ready(void)
{
    return (inb(serial_port + REG_LINE_STATUS) & LSR_THR_EMPTY) != 0;
}

void serial_putc(char c)
{
    if (serial_port == 0) {
        return;
    }
    if (c == '\n') {
        serial_putc('\r');
    }
    while (!serial_tx_ready()) {
        /* spin until the transmit holding register drains */
    }
    outb(serial_port + REG_DATA, (u8)c);
}

void serial_write(const char *s)
{
    while (*s) {
        serial_putc(*s++);
    }
}
