#include <dibos/panic.h>
#include <dibos/console.h>
#include <dibos/isr.h>
#include <dibos/vga.h>

/* Provided complete: this is diagnostic plumbing, and you will want it working
 * BEFORE you start debugging the parts you are implementing. A kernel without a
 * panic handler fails by silently rebooting, which tells you nothing. */

/* noreturn must propagate: panic() is declared noreturn, so the compiler has to
 * be able to prove the call to this never comes back. Without the attribute it
 * reports "'noreturn' function does return" -- which -Werror turns into a build
 * failure, correctly. */
__attribute__((noreturn)) static void halt_forever(void)
{
    for (;;) {
        __asm__ volatile("cli; hlt");
    }
}

static void print_banner(const char *message)
{
    vga_set_color(VGA_WHITE, VGA_RED);
    console_write("\n*** KERNEL PANIC ***\n");
    vga_set_color(VGA_LIGHT_RED, VGA_BLACK);
    console_write(message);
    console_write("\n");
    vga_set_color(VGA_LIGHT_GREY, VGA_BLACK);
}

void backtrace(u32 ebp, int max_frames)
{
    console_write("backtrace:\n");

    /* A standard 32-bit stack frame:
     *     [ebp + 0] = caller's saved EBP
     *     [ebp + 4] = return address into the caller
     * Walking that chain recovers the call stack. This only works because the
     * kernel is compiled without -fomit-frame-pointer. */
    for (int frame = 0; frame < max_frames && ebp != 0; frame++) {
        u32 *frame_ptr = (u32 *)ebp;
        u32  next_ebp  = frame_ptr[0];
        u32  ret_addr  = frame_ptr[1];

        if (ret_addr == 0) {
            break;
        }

        console_write("  #");
        console_write_dec((u32)frame);
        console_write("  ");
        console_write_hex(ret_addr);
        console_write("\n");

        /* Stop if the chain stops climbing: that means the frame pointer is
         * garbage and we are about to read arbitrary memory. */
        if (next_ebp <= ebp) {
            break;
        }
        ebp = next_ebp;
    }
}

void panic(const char *message)
{
    print_banner(message);

    u32 ebp;
    __asm__ volatile("mov %%ebp, %0" : "=r"(ebp));
    backtrace(ebp, 12);

    console_write("\nsystem halted.\n");
    halt_forever();
}

void panic_regs(const char *message, struct registers *regs)
{
    print_banner(message);

    console_write("exception : ");
    console_write(isr_exception_name(regs->int_no));
    console_write("  (vector ");
    console_write_dec(regs->int_no);
    console_write(")\n");

    console_write("err_code  : ");
    console_write_hex(regs->err_code);
    console_write("\n");

    /* For a page fault the faulting linear address is in CR2, not in any
     * general register and not on the stack. It is the single most useful
     * value when debugging Phase 3. */
    if (regs->int_no == 14) {
        u32 cr2;
        __asm__ volatile("mov %%cr2, %0" : "=r"(cr2));
        console_write("cr2 (fault addr) : ");
        console_write_hex(cr2);
        console_write("\n");

        /* Error code bits, SDM Vol. 3A 4.7 */
        console_write("cause     : ");
        console_write((regs->err_code & 0x1) ? "protection violation" : "page not present");
        console_write((regs->err_code & 0x2) ? ", on write" : ", on read");
        console_write((regs->err_code & 0x4) ? ", from user mode" : ", from kernel mode");
        console_write("\n");
    }

    console_write("eip       : ");
    console_write_hex(regs->eip);
    console_write("\ncs        : ");
    console_write_hex(regs->cs);
    console_write("\neflags    : ");
    console_write_hex(regs->eflags);
    console_write("\n");

    console_write("eax="); console_write_hex(regs->eax);
    console_write(" ebx="); console_write_hex(regs->ebx);
    console_write(" ecx="); console_write_hex(regs->ecx);
    console_write(" edx="); console_write_hex(regs->edx);
    console_write("\nesi="); console_write_hex(regs->esi);
    console_write(" edi="); console_write_hex(regs->edi);
    console_write(" ebp="); console_write_hex(regs->ebp);
    console_write("\n\n");

    backtrace(regs->ebp, 12);

    console_write("\nsystem halted.\n");
    halt_forever();
}
