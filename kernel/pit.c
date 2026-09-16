#include <dibos/pit.h>
#include <dibos/isr.h>
#include <dibos/io.h>
#include <dibos/console.h>

/* ===========================================================================
 * PHASE 2, TASK 5 of 6 -- programmable interval timer
 *
 * Goal: a periodic IRQ0 at a known frequency.
 * Verify: the tick counter climbs steadily. This is the heartbeat that makes
 *         preemptive scheduling possible in Phase 4 -- without it, a task that
 *         never yields can never be descheduled.
 * ======================================================================== */

/* volatile: this is written by an interrupt handler and read by normal kernel
 * code. Without volatile the compiler may cache it in a register and produce a
 * loop that never sees it change. (volatile gives VISIBILITY only -- it is not
 * atomicity, which becomes a real problem in Phase 7.) */
static volatile u64 tick_count;

u64 pit_ticks(void)
{
    return tick_count;
}

static void pit_handler(struct registers *regs)
{
    (void)regs;
    tick_count++;

    /* === OPTIONAL ==========================================================
     * A visible sign of life, e.g. every 100 ticks:
     *
     *   if (tick_count % 100 == 0) { console_write("."); }
     *
     * Keep interrupt handlers short. Anything slow here delays every other
     * interrupt on the machine.
     * ===================================================================== */
}

void pit_init(u32 frequency_hz)
{
    /* === YOUR CODE HERE ====================================================
     *
     *   u32 divisor = PIT_FREQUENCY / frequency_hz;
     *
     *   isr_register_handler(IRQ0_TIMER, pit_handler);
     *
     *   outb(PIT_COMMAND,  PIT_CMD_CH0_SQUARE);
     *   outb(PIT_CH0_DATA, (u8)(divisor & 0xFF));         // low byte first
     *   outb(PIT_CH0_DATA, (u8)((divisor >> 8) & 0xFF));  // then high byte
     *
     *   pic_clear_mask(0);    // unmask IRQ0 so the PIC will deliver it
     *
     * The command byte selected "access mode lo/hi", so the chip expects
     * exactly two writes in that order. One write, or the wrong order, gives
     * a wildly wrong frequency rather than an error.
     *
     * Guard the division: frequency_hz == 0 is a #DE divide error, which is a
     * memorable but avoidable way to test your exception handler.
     * ===================================================================== */
    (void)frequency_hz;
    (void)pit_handler;

    console_write("[pit ] NOT IMPLEMENTED -- kernel/pit.c\n");
}
