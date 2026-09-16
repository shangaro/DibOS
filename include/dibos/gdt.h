#ifndef DIBOS_GDT_H
#define DIBOS_GDT_H

#include <dibos/types.h>

/* Global Descriptor Table.
 *
 * GRUB already installed a GDT before jumping to us, but it is in memory we do
 * not own and may reuse at any time. Installing our own is the first act of
 * actually controlling the machine.
 *
 * DibOS uses a FLAT model: every segment spans the whole 4 GiB address space,
 * so segmentation effectively disappears and all memory protection comes from
 * paging instead (Phase 3). x86 still requires the descriptors to exist, and
 * still uses the ring bits in them, so we cannot skip this.
 *
 * Selector = (index << 3) | (TI << 2) | RPL.  With TI=0 (GDT) and RPL=0
 * (ring 0), entry 1 is selector 0x08 and entry 2 is selector 0x10.
 */

#define GDT_ENTRIES        5

#define GDT_NULL_SEL       0x00
#define GDT_KERNEL_CODE    0x08   /* entry 1, ring 0 */
#define GDT_KERNEL_DATA    0x10   /* entry 2, ring 0 */
#define GDT_USER_CODE      0x1B   /* entry 3, ring 3 -> (3 << 3) | 3 */
#define GDT_USER_DATA      0x23   /* entry 4, ring 3 -> (4 << 3) | 3 */

/* Access byte bits (Intel SDM Vol. 3A, 3.4.5) */
#define GDT_ACCESS_PRESENT 0x80
#define GDT_ACCESS_RING0   0x00
#define GDT_ACCESS_RING3   0x60
#define GDT_ACCESS_SEGMENT 0x10   /* 1 = code/data, 0 = system (TSS, gates) */
#define GDT_ACCESS_EXEC    0x08   /* 1 = code segment */
#define GDT_ACCESS_RW      0x02   /* code: readable; data: writable */

/* Granularity/flags nibble, stored in the high 4 bits of the granularity byte */
#define GDT_FLAG_GRAN_4K   0x80   /* limit is counted in 4 KiB pages, not bytes */
#define GDT_FLAG_32BIT     0x40   /* 32-bit protected mode segment */

/* A GDT descriptor is 8 bytes with the base and limit split across
 * non-contiguous fields -- a backwards-compatibility scar from the 80286.
 * packed is mandatory: any padding the compiler inserts makes the CPU read
 * garbage. */
struct gdt_entry {
    u16 limit_low;
    u16 base_low;
    u8  base_middle;
    u8  access;
    u8  granularity;   /* high 4 bits = flags, low 4 bits = limit bits 16-19 */
    u8  base_high;
} __attribute__((packed));

/* What LGDT actually loads: a 16-bit byte-length-minus-one and a 32-bit base. */
struct gdt_ptr {
    u16 limit;
    u32 base;
} __attribute__((packed));

void gdt_init(void);

/* boot/gdt_flush.asm -- loads GDTR then far-jumps to reload CS.
 * CS cannot be assigned with MOV; only a far jump, call, or return changes it. */
extern void gdt_flush(u32 gdt_ptr_addr);

#endif /* DIBOS_GDT_H */
