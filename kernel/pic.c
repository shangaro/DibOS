#include <dibos/pic.h>
#include <dibos/io.h>
#include <dibos/console.h>

/* ===========================================================================
 * PHASE 2, TASK 4 of 6 -- remap the 8259 PICs
 *
 * Goal: move hardware IRQ 0-15 from vectors 0x08-0x0F / 0x70-0x77 to 0x20-0x2F.
 * Verify: a timer tick invokes your IRQ0 handler rather than being mistaken
 *         for a #DF double fault.
 * ======================================================================== */

void pic_remap(u8 master_offset, u8 slave_offset)
{
    /* === YOUR CODE HERE ====================================================
     *
     * The 8259 has no "set vector offset" register. Reconfiguring it means
     * restarting its initialisation sequence: after ICW1 it expects exactly
     * three more bytes on its DATA port, in a fixed order, with no other
     * access in between.
     *
     *   u8 mask1 = inb(PIC1_DATA);        // preserve the current masks:
     *   u8 mask2 = inb(PIC2_DATA);        // initialisation clears them
     *
     *   outb(PIC1_CMD, ICW1_INIT | ICW1_ICW4);   io_wait();
     *   outb(PIC2_CMD, ICW1_INIT | ICW1_ICW4);   io_wait();
     *
     *   outb(PIC1_DATA, master_offset);   io_wait();   // ICW2: vector offset
     *   outb(PIC2_DATA, slave_offset);    io_wait();
     *
     *   outb(PIC1_DATA, 0x04);            io_wait();   // ICW3: slave on IRQ2
     *   outb(PIC2_DATA, 0x02);            io_wait();   // ICW3: "I am slave 2"
     *
     *   outb(PIC1_DATA, ICW4_8086);       io_wait();
     *   outb(PIC2_DATA, ICW4_8086);       io_wait();
     *
     *   outb(PIC1_DATA, mask1);
     *   outb(PIC2_DATA, mask2);
     *
     * Note the asymmetry in ICW3: the master gets a BITMASK (0x04 = bit 2 =
     * "a slave is attached to line 2"), the slave gets an ID NUMBER (2). Same
     * fact, two encodings, because the two chips read the byte differently.
     *
     * io_wait() exists because the 8259 is slower than the CPU bus and can
     * miss back-to-back writes on real hardware. QEMU will forgive you; a
     * 1990s motherboard will not.
     * ===================================================================== */
    (void)master_offset; (void)slave_offset;

    console_write("[pic ] NOT IMPLEMENTED -- kernel/pic.c\n");
}

void pic_send_eoi(u8 irq)
{
    /* === YOUR CODE HERE ====================================================
     *
     *   if (irq >= 8) outb(PIC2_CMD, PIC_EOI);   // slave FIRST
     *   outb(PIC1_CMD, PIC_EOI);                 // master ALWAYS
     *
     * IRQ 8-15 arrive at the CPU via the master's IRQ2 line, so both chips
     * consider the interrupt in service and both must be told it is finished.
     * Acknowledging only the slave leaves the master permanently blocked --
     * and the master blocking IRQ2 blocks ALL of IRQ 8-15.
     * ===================================================================== */
    (void)irq;
}

void pic_set_mask(u8 irq)
{
    /* Masking = setting the bit in the Interrupt Mask Register.
     *   port = (irq < 8) ? PIC1_DATA : PIC2_DATA;  and irq &= 7 for the slave.
     *   outb(port, inb(port) | (1 << irq)); */
    (void)irq;
}

void pic_clear_mask(u8 irq)
{
    /* Unmasking = clearing that bit:  outb(port, inb(port) & ~(1 << irq)); */
    (void)irq;
}

u16 pic_get_isr(void)
{
    /* The In-Service Register says which interrupts the PIC currently believes
     * are being handled. Reading it requires an OCW3 command byte first.
     * Used by isr_dispatch() to identify spurious IRQ7/IRQ15.
     *
     *   outb(PIC1_CMD, PIC_READ_ISR);
     *   outb(PIC2_CMD, PIC_READ_ISR);
     *   return (u16)((inb(PIC2_CMD) << 8) | inb(PIC1_CMD)); */
    return 0;
}
