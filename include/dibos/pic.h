#ifndef DIBOS_PIC_H
#define DIBOS_PIC_H

#include <dibos/types.h>

/* 8259 Programmable Interrupt Controller -- two chips, cascaded.
 * The slave's output is wired into the master's IRQ2 line, which is why IRQ2
 * itself is never usable and why acknowledging IRQ8-15 requires an EOI to BOTH.
 *
 * On reset the PICs deliver IRQ0-7 on vectors 0x08-0x0F. Those collide head-on
 * with CPU exceptions 8-15 (#DF, #TS, #NP, #SS, #GP, #PF ...), so a timer tick
 * is indistinguishable from a double fault. Remapping is not an optimisation;
 * it is a correctness requirement.
 */

#define PIC1_CMD   0x20
#define PIC1_DATA  0x21
#define PIC2_CMD   0xA0
#define PIC2_DATA  0xA1

#define PIC_EOI    0x20   /* End Of Interrupt */

/* ICW1 */
#define ICW1_INIT  0x10
#define ICW1_ICW4  0x01   /* ICW4 will follow */
/* ICW4 */
#define ICW4_8086  0x01   /* 8086/88 mode rather than MCS-80/85 */

/* Read Interrupt Service Register -- used to tell a real IRQ7/IRQ15 from a
 * spurious one. */
#define PIC_READ_ISR 0x0B

void pic_remap(u8 master_offset, u8 slave_offset);
void pic_send_eoi(u8 irq);
void pic_set_mask(u8 irq);
void pic_clear_mask(u8 irq);
u16  pic_get_isr(void);

#endif /* DIBOS_PIC_H */
