#include <dibos/idt.h>
#include <dibos/gdt.h>
#include <dibos/isr.h>
#include <dibos/string.h>
#include <dibos/console.h>

/* ===========================================================================
 * PHASE 2, TASK 2 of 6 -- Interrupt Descriptor Table
 *
 * Goal: point vectors 0-31 at the isrN stubs and 32-47 at the irqN stubs.
 * Verify: `int $3` from C reaches your handler instead of rebooting the VM.
 * ======================================================================== */

static struct idt_entry idt_entries[IDT_ENTRIES];
static struct idt_ptr   idt_pointer;

/* Declared in boot/isr_stubs.asm. Their addresses are all we need -- they are
 * never called from C, only jumped to by the CPU. */
extern void isr0(void);  extern void isr1(void);  extern void isr2(void);
extern void isr3(void);  extern void isr4(void);  extern void isr5(void);
extern void isr6(void);  extern void isr7(void);  extern void isr8(void);
extern void isr9(void);  extern void isr10(void); extern void isr11(void);
extern void isr12(void); extern void isr13(void); extern void isr14(void);
extern void isr15(void); extern void isr16(void); extern void isr17(void);
extern void isr18(void); extern void isr19(void); extern void isr20(void);
extern void isr21(void); extern void isr22(void); extern void isr23(void);
extern void isr24(void); extern void isr25(void); extern void isr26(void);
extern void isr27(void); extern void isr28(void); extern void isr29(void);
extern void isr30(void); extern void isr31(void);

extern void irq0(void);  extern void irq1(void);  extern void irq2(void);
extern void irq3(void);  extern void irq4(void);  extern void irq5(void);
extern void irq6(void);  extern void irq7(void);  extern void irq8(void);
extern void irq9(void);  extern void irq10(void); extern void irq11(void);
extern void irq12(void); extern void irq13(void); extern void irq14(void);
extern void irq15(void);

/* Indexed tables make the init loop trivial and remove 48 chances to typo a
 * vector number. */
static void (*const exception_stubs[32])(void) = {
    isr0,  isr1,  isr2,  isr3,  isr4,  isr5,  isr6,  isr7,
    isr8,  isr9,  isr10, isr11, isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31
};

static void (*const irq_stubs[16])(void) = {
    irq0,  irq1,  irq2,  irq3,  irq4,  irq5,  irq6,  irq7,
    irq8,  irq9,  irq10, irq11, irq12, irq13, irq14, irq15
};

void idt_set_gate(u8 vector, u32 handler, u16 selector, u8 flags)
{
    /* === YOUR CODE HERE ====================================================
     *
     *   idt_entries[vector].base_low    = handler & 0xFFFF;
     *   idt_entries[vector].base_high   = (handler >> 16) & 0xFFFF;
     *   idt_entries[vector].selector    = selector;
     *   idt_entries[vector].always_zero = 0;
     *   idt_entries[vector].flags       = flags;
     *
     * `selector` must name a CODE segment in the GDT -- GDT_KERNEL_CODE. The
     * CPU loads CS from it on entry, so a data selector here produces a
     * general protection fault the instant any interrupt fires.
     * ===================================================================== */
    (void)vector; (void)handler; (void)selector; (void)flags;
}

void idt_init(void)
{
    memset(idt_entries, 0, sizeof(idt_entries));

    idt_pointer.limit = (u16)(sizeof(idt_entries) - 1);
    idt_pointer.base  = (u32)(uintptr_t)idt_entries;

    /* === YOUR CODE HERE ====================================================
     *
     *   for (int v = 0; v < 32; v++)
     *       idt_set_gate((u8)v, (u32)(uintptr_t)exception_stubs[v],
     *                    GDT_KERNEL_CODE, IDT_KERNEL_GATE);
     *
     *   for (int i = 0; i < 16; i++)
     *       idt_set_gate((u8)(IRQ_BASE + i), (u32)(uintptr_t)irq_stubs[i],
     *                    GDT_KERNEL_CODE, IDT_KERNEL_GATE);
     *
     *   idt_flush((u32)(uintptr_t)&idt_pointer);
     *
     * Entries left zeroed are "not present". Taking an interrupt on one is
     * itself a fault, which is correct behaviour -- better a clean #GP than
     * a jump to address 0.
     *
     * ORDER MATTERS: gdt_init() must run first, because these gates reference
     * GDT_KERNEL_CODE. Loading an IDT that points into a GDT you have not
     * installed yet is a triple fault waiting for the first interrupt.
     * ===================================================================== */
    (void)exception_stubs;
    (void)irq_stubs;

    console_write("[idt ] NOT IMPLEMENTED -- kernel/idt.c\n");
}
