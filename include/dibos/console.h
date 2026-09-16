#ifndef DIBOS_CONSOLE_H
#define DIBOS_CONSOLE_H

#include <dibos/types.h>

/* Fans every message out to both VGA text mode and COM1.
 * Serial is the one that matters in Codespaces: there is no display there. */
void console_init(void);
void console_write(const char *s);
void console_putc(char c);
void console_write_hex(u32 value);
void console_write_dec(u32 value);

#endif /* DIBOS_CONSOLE_H */
