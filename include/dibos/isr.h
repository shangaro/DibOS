#ifndef DIBOS_ISR_H
#define DIBOS_ISR_H

#include <dibos/types.h>
#include <dibos/regs.h>

/* Vector numbers for the hardware IRQs, after pic_remap() has moved them
 * out of the CPU exception range. */
#define IRQ_BASE      32
#define IRQ0_TIMER    (IRQ_BASE + 0)
#define IRQ1_KEYBOARD (IRQ_BASE + 1)
#define IRQ7_SPURIOUS (IRQ_BASE + 7)
#define IRQ15_SPURIOUS (IRQ_BASE + 15)

typedef void (*isr_handler_t)(struct registers *regs);

void isr_install(void);
void isr_register_handler(u8 vector, isr_handler_t handler);

/* Called from the assembly common stub. Not called from C. */
void isr_dispatch(struct registers *regs);

/* Human-readable name for CPU exception vectors 0-31. */
const char *isr_exception_name(u32 vector);

#endif /* DIBOS_ISR_H */
