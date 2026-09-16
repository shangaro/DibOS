#ifndef DIBOS_SERIAL_H
#define DIBOS_SERIAL_H

#include <dibos/types.h>

#define SERIAL_COM1 0x3F8

bool serial_init(u16 port);
void serial_putc(char c);
void serial_write(const char *s);

#endif /* DIBOS_SERIAL_H */
