#ifndef DIBOS_IO_H
#define DIBOS_IO_H

#include <dibos/types.h>

/* Port-mapped I/O. x86 keeps a 64 KiB address space separate from RAM, reachable
 * only through the IN/OUT instructions -- there is no C operator for it. */

static inline void outb(u16 port, u8 value)
{
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline u8 inb(u16 port)
{
    u8 value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void io_wait(void)
{
    /* Port 0x80 is an unused POST-code port; writing to it burns ~1us so slow
     * legacy devices can settle between programming steps. */
    outb(0x80, 0);
}

#endif /* DIBOS_IO_H */
