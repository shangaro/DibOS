#include <dibos/gdt.h>
#include <dibos/string.h>
#include <dibos/console.h>

/* ===========================================================================
 * PHASE 2, TASK 1 of 6 -- Global Descriptor Table
 *
 * Goal: replace GRUB's GDT with one we own, using a flat memory model.
 * Verify: after gdt_flush(), the kernel keeps running and printing. If the
 *         descriptors are malformed the far jump faults and QEMU reboots --
 *         run with `-d int,cpu_reset` to see it happen.
 * ======================================================================== */

static struct gdt_entry gdt_entries[GDT_ENTRIES];
static struct gdt_ptr   gdt_pointer;

/* Encode one descriptor.
 *
 * The 80286 had 24-bit bases and 16-bit limits. The 80386 widened both but had
 * to keep the original field offsets for compatibility, so the extra bits were
 * bolted on wherever there was room. That is why base and limit are each split
 * across three non-adjacent fields. It is ugly, and it is load-bearing.
 *
 *   base   32 bits -> base_low(16) | base_middle(8)        | base_high(8)
 *   limit  20 bits -> limit_low(16)| granularity low 4 bits
 *   flags   4 bits -> granularity high 4 bits
 */
static void gdt_set_entry(int index, u32 base, u32 limit, u8 access, u8 flags)
{
    /* === YOUR CODE HERE ====================================================
     *
     *   gdt_entries[index].base_low    = base & 0xFFFF;
     *   gdt_entries[index].base_middle = (base >> 16) & 0xFF;
     *   gdt_entries[index].base_high   = (base >> 24) & 0xFF;
     *
     *   gdt_entries[index].limit_low   = limit & 0xFFFF;
     *   gdt_entries[index].granularity = ((limit >> 16) & 0x0F) | (flags & 0xF0);
     *
     *   gdt_entries[index].access      = access;
     *
     * Watch the granularity byte: its low nibble is limit bits 16-19 and its
     * high nibble is the flags. Masking either side wrongly silently produces
     * a segment of the wrong size.
     * ===================================================================== */
    (void)index; (void)base; (void)limit; (void)access; (void)flags;
}

void gdt_init(void)
{
    memset(gdt_entries, 0, sizeof(gdt_entries));

    /* LGDT wants the size in bytes MINUS ONE. A limit of N means "N+1 bytes
     * are valid", so passing sizeof() directly makes the CPU believe in one
     * descriptor more than exists. */
    gdt_pointer.limit = (u16)(sizeof(gdt_entries) - 1);
    gdt_pointer.base  = (u32)(uintptr_t)gdt_entries;

    /* === YOUR CODE HERE ====================================================
     *
     * Five entries. Base 0 and limit 0xFFFFF with GDT_FLAG_GRAN_4K gives each
     * a span of 0xFFFFF * 4 KiB = 4 GiB -- the whole address space. That is
     * the "flat model": segmentation is present but neutralised.
     *
     *   0  null descriptor -- required by the architecture; loading selector 0
     *      into a data register is the legal way to say "no segment"
     *        gdt_set_entry(0, 0, 0, 0, 0);
     *
     *   1  kernel code  access = PRESENT|RING0|SEGMENT|EXEC|RW
     *   2  kernel data  access = PRESENT|RING0|SEGMENT|RW
     *   3  user code    access = PRESENT|RING3|SEGMENT|EXEC|RW
     *   4  user data    access = PRESENT|RING3|SEGMENT|RW
     *
     *   flags for all four = GDT_FLAG_GRAN_4K | GDT_FLAG_32BIT
     *
     * Entries 3 and 4 are unused until Phase 5, but defining them now keeps
     * the selector numbering stable so nothing has to be renumbered later.
     *
     * Then commit it:
     *
     *   gdt_flush((u32)(uintptr_t)&gdt_pointer);
     *
     * gdt_flush (boot/descriptor.asm) loads GDTR, reloads the data segment
     * registers, and far-jumps to reload CS. Read it -- it explains why CS
     * needs special treatment.
     * ===================================================================== */
    gdt_set_entry(0, 0, 0, 0, 0);

    console_write("[gdt ] NOT IMPLEMENTED -- kernel/gdt.c\n");
}
