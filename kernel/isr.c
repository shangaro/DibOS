#include <dibos/isr.h>
#include <dibos/idt.h>
#include <dibos/pic.h>
#include <dibos/panic.h>
#include <dibos/console.h>
#include <dibos/string.h>

/* ===========================================================================
 * PHASE 2, TASK 3 of 6 -- interrupt dispatch
 *
 * Every one of the 48 assembly stubs converges on isr_dispatch(). Its job is
 * to route the vector to a registered C handler, or, if there is none and the
 * vector is a CPU exception, to panic with useful diagnostics.
 *
 * Verify: the Phase 2 exit criterion -- dereference 0xDEADBEEF and get a page
 *         fault dump naming the faulting address, not a silent reboot.
 * ======================================================================== */

/* Pure data, provided complete -- there is nothing to learn from typing it. */
static const char *const exception_names[32] = {
    "Divide Error",                 "Debug",
    "Non-Maskable Interrupt",       "Breakpoint",
    "Overflow",                     "BOUND Range Exceeded",
    "Invalid Opcode",               "Device Not Available",
    "Double Fault",                 "Coprocessor Segment Overrun",
    "Invalid TSS",                  "Segment Not Present",
    "Stack-Segment Fault",          "General Protection Fault",
    "Page Fault",                   "Reserved",
    "x87 Floating-Point Error",     "Alignment Check",
    "Machine Check",                "SIMD Floating-Point Exception",
    "Virtualization Exception",     "Control Protection Exception",
    "Reserved", "Reserved", "Reserved", "Reserved",
    "Reserved", "Reserved", "Reserved",
    "Hypervisor Injection",         "VMM Communication Exception",
    "Security Exception"
};

const char *isr_exception_name(u32 vector)
{
    if (vector < 32) {
        return exception_names[vector];
    }
    if (vector >= IRQ_BASE && vector < IRQ_BASE + 16) {
        return "Hardware IRQ";
    }
    return "Unknown interrupt";
}

static isr_handler_t handlers[IDT_ENTRIES];

void isr_register_handler(u8 vector, isr_handler_t handler)
{
    handlers[vector] = handler;
}

void isr_install(void)
{
    memset(handlers, 0, sizeof(handlers));
}

/* Called from isr_common in boot/isr_stubs.asm. */
void isr_dispatch(struct registers *regs)
{
    /* === YOUR CODE HERE ====================================================
     *
     * Sketch:
     *
     *   1. Spurious-IRQ check FIRST, before anything else.
     *      The 8259 raises IRQ7 (vector 39) or IRQ15 (vector 47) when a line
     *      glitches. These are phantom interrupts: the corresponding bit in
     *      the In-Service Register is NOT set. Sending an EOI for one confuses
     *      the PIC into dropping a later real interrupt.
     *
     *          if (regs->int_no == IRQ7_SPURIOUS && !(pic_get_isr() & (1 << 7)))
     *              return;                       // no EOI -- just leave
     *          if (regs->int_no == IRQ15_SPURIOUS && !(pic_get_isr() & (1 << 15))) {
     *              pic_send_eoi(2);              // master only: it does not know
     *              return;                       // the slave's IRQ was spurious
     *          }
     *
     *   2. Call the registered handler, if any:
     *
     *          isr_handler_t h = handlers[regs->int_no];
     *          if (h) h(regs);
     *
     *   3. If it was a hardware IRQ, acknowledge it. THIS IS THE ONE PEOPLE
     *      FORGET. Without an EOI the PIC believes the interrupt is still
     *      being serviced and will never raise that line again -- the symptom
     *      is "my timer ticks exactly once".
     *
     *          if (regs->int_no >= IRQ_BASE && regs->int_no < IRQ_BASE + 16)
     *              pic_send_eoi((u8)(regs->int_no - IRQ_BASE));
     *
     *   4. An unhandled CPU exception must not simply return. Returning
     *      restarts the faulting instruction, which faults again, forever.
     *
     *          else if (regs->int_no < 32 && !h)
     *              panic_regs("unhandled CPU exception", regs);
     *
     * Order matters: EOI must be sent AFTER the handler runs but BEFORE iret,
     * or a fast-repeating device can re-enter before you are ready.
     * ===================================================================== */
    (void)regs;
}
