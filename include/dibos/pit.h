#ifndef DIBOS_PIT_H
#define DIBOS_PIT_H

#include <dibos/types.h>

/* 8253/8254 Programmable Interval Timer.
 *
 * Channel 0 is wired to IRQ0. It counts down from a 16-bit divisor at a fixed
 * 1.193182 MHz and fires when it reaches zero, so:
 *
 *     divisor = 1193182 / desired_hz
 *
 * The 1.193182 MHz is one third of the NTSC colourburst frequency -- an
 * accident of 1981 cost-cutting that every x86 kernel since has had to encode.
 *
 * This timer is what makes preemption possible in Phase 4: without a periodic
 * interrupt, a task that never yields can never be taken off the CPU.
 */

#define PIT_FREQUENCY 1193182u

#define PIT_CH0_DATA  0x40
#define PIT_COMMAND   0x43

/* Command byte: channel 0, access lo+hi byte, mode 3 (square wave), binary */
#define PIT_CMD_CH0_SQUARE 0x36

void pit_init(u32 frequency_hz);
u64  pit_ticks(void);

#endif /* DIBOS_PIT_H */
