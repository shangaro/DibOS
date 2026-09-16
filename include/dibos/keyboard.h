#ifndef DIBOS_KEYBOARD_H
#define DIBOS_KEYBOARD_H

#include <dibos/types.h>

/* PS/2 keyboard on IRQ1.
 *
 * The controller hands you a SCANCODE, not a character. Scancode set 1:
 * bit 7 clear = key pressed, bit 7 set = key released (the "break" code, which
 * is the make code | 0x80). Translating to ASCII requires a layout table and
 * shift/caps state -- the keyboard hardware knows nothing about letters.
 *
 * The golden rule of interrupt handlers applies here with force: read the byte
 * from the data port even if you intend to discard it. The controller will not
 * raise another interrupt until its output buffer has been drained, so a
 * handler that skips the read silently kills the keyboard.
 */

#define PS2_DATA   0x60
#define PS2_STATUS 0x64

#define SCANCODE_RELEASE_MASK 0x80

void keyboard_init(void);

#endif /* DIBOS_KEYBOARD_H */
