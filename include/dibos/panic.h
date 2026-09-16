#ifndef DIBOS_PANIC_H
#define DIBOS_PANIC_H

#include <dibos/types.h>
#include <dibos/regs.h>

/* Unrecoverable kernel error. Prints diagnostics and halts forever.
 * Never returns -- noreturn lets the compiler drop the code after a call. */
__attribute__((noreturn)) void panic(const char *message);

__attribute__((noreturn)) void panic_regs(const char *message, struct registers *regs);

/* Walks saved EBP frame pointers to print return addresses.
 * Only works because the kernel is built without -fomit-frame-pointer. */
void backtrace(u32 ebp, int max_frames);

#endif /* DIBOS_PANIC_H */
