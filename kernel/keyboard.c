#include <dibos/keyboard.h>
#include <dibos/isr.h>
#include <dibos/io.h>
#include <dibos/console.h>

/* ===========================================================================
 * PHASE 2, TASK 6 of 6 -- PS/2 keyboard
 *
 * Goal: typing in QEMU echoes characters to the serial console.
 * Verify: half of the Phase 2 exit criterion. This is also your first piece of
 *         genuinely asynchronous input -- the CPU was doing something else
 *         when the key arrived.
 * ======================================================================== */

/* US QWERTY, scancode set 1, unshifted. Index = make code.
 * Provided complete: it is a lookup table, not a lesson. */
static const char scancode_to_ascii[128] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t','q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'','`',
    0,   '\\','z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',
    0,   '*', 0,   ' ', 0,
    /* remainder (function keys, keypad, etc.) left as 0 */
};

static void keyboard_handler(struct registers *regs)
{
    (void)regs;

    /* === YOUR CODE HERE ====================================================
     *
     *   u8 scancode = inb(PS2_DATA);
     *
     * READ THE PORT UNCONDITIONALLY, even for keys you ignore. The controller
     * will not raise another interrupt until its output buffer is drained, so
     * an early `return` before this read permanently kills the keyboard.
     *
     *   if (scancode & SCANCODE_RELEASE_MASK)
     *       return;                       // key-up: ignore for now
     *
     *   char c = scancode_to_ascii[scancode & 0x7F];
     *   if (c) console_putc(c);            // or build a line buffer
     *
     * Extensions worth doing: track shift (0x2A / 0x36) and caps lock (0x3A)
     * to get a second table for uppercase; handle the 0xE0 prefix that marks
     * extended keys such as the arrows.
     * ===================================================================== */
    (void)scancode_to_ascii;
}

void keyboard_init(void)
{
    /* === YOUR CODE HERE ====================================================
     *
     *   isr_register_handler(IRQ1_KEYBOARD, keyboard_handler);
     *   pic_clear_mask(1);
     *
     * Drain any byte left in the output buffer first -- if the controller is
     * holding one from before we booted, it will never raise IRQ1:
     *
     *   while (inb(PS2_STATUS) & 0x01) (void)inb(PS2_DATA);
     * ===================================================================== */
    (void)keyboard_handler;

    console_write("[kbd ] NOT IMPLEMENTED -- kernel/keyboard.c\n");
}
