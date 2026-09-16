#ifndef DIBOS_IDT_H
#define DIBOS_IDT_H

#include <dibos/types.h>

/* Interrupt Descriptor Table.
 *
 * 256 entries mapping a vector number to a handler address plus the privilege
 * rules for entering it. Unlike the GDT there is no default to inherit: until
 * we load an IDT, any exception is unhandled, which on x86 escalates
 * fault -> double fault -> triple fault -> silent machine reset.
 *
 * Vector layout after pic_remap():
 *    0-31    CPU exceptions (fixed by Intel, not negotiable)
 *   32-47    hardware IRQs 0-15, moved here by remapping the 8259 PICs
 *   48-255   free; 0x80 is the traditional syscall vector (Phase 5)
 */

#define IDT_ENTRIES 256

/* Type/attribute byte */
#define IDT_PRESENT      0x80
#define IDT_RING0        0x00
#define IDT_RING3        0x60
#define IDT_GATE_INT32   0x0E   /* 32-bit interrupt gate: clears IF on entry */
#define IDT_GATE_TRAP32  0x0F   /* 32-bit trap gate:      leaves IF alone */

/* Use an INTERRUPT gate for hardware IRQs so the handler cannot be interrupted
 * by the same line re-firing before it has acknowledged the PIC. */
#define IDT_KERNEL_GATE  (IDT_PRESENT | IDT_RING0 | IDT_GATE_INT32)

struct idt_entry {
    u16 base_low;
    u16 selector;      /* a GDT code selector -- GDT_KERNEL_CODE */
    u8  always_zero;
    u8  flags;
    u16 base_high;
} __attribute__((packed));

struct idt_ptr {
    u16 limit;
    u32 base;
} __attribute__((packed));

void idt_init(void);
void idt_set_gate(u8 vector, u32 handler, u16 selector, u8 flags);

/* boot/isr_stubs.asm */
extern void idt_flush(u32 idt_ptr_addr);

#endif /* DIBOS_IDT_H */
