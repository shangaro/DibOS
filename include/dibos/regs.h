#ifndef DIBOS_REGS_H
#define DIBOS_REGS_H

#include <dibos/types.h>

/* CPU state captured by the common interrupt stub in boot/isr_stubs.asm.
 *
 * The field order is NOT arbitrary and must NEVER be reordered casually: it
 * mirrors, from low address to high, exactly what is on the stack when
 * isr_dispatch() is called. Reading the stub alongside this struct is the
 * fastest way to understand it.
 *
 *   pushed last  (lowest address)
 *     ds                      <- our `push eax` after reading DS
 *     edi esi ebp esp         <- pusha, which pushes EAX first and EDI last,
 *     ebx edx ecx eax            so EDI ends up at the LOWEST address
 *     int_no                  <- our `push dword <n>`
 *     err_code                <- CPU-supplied, or our dummy 0
 *     eip cs eflags           <- pushed by the CPU on every interrupt
 *     useresp ss              <- pushed by the CPU ONLY on a privilege change
 *   pushed first (highest address)
 *
 * esp_unused holds the value pusha recorded, which is meaningless to us.
 * useresp/ss are only valid when the interrupt came from ring 3 -- that is
 * Phase 5's problem, not Phase 2's.
 */
struct registers {
    u32 ds;
    u32 edi, esi, ebp, esp_unused, ebx, edx, ecx, eax;
    u32 int_no, err_code;
    u32 eip, cs, eflags, useresp, ss;
};

#endif /* DIBOS_REGS_H */
