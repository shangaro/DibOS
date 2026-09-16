; Descriptor table loading. Both routines take a pointer argument at [esp+4]
; (cdecl) and must be written in assembly: no C construct can load GDTR/IDTR,
; and none can change CS.

section .text

global gdt_flush
; void gdt_flush(u32 gdt_ptr_addr)
gdt_flush:
    mov  eax, [esp + 4]
    lgdt [eax]                  ; GDTR now points at our table

    ; Data segment registers take effect on the next MOV, so reloading them is
    ; straightforward. 0x10 is GDT entry 2 -- the kernel data segment.
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; CS is different: there is no `mov cs, ax`. The only instructions that
    ; change CS are far jump, far call and far return. We therefore jump to the
    ; very next instruction, but through the new code selector (0x08), which
    ; forces the CPU to reload CS from our GDT.
    jmp 0x08:.reload_cs
.reload_cs:
    ret

global idt_flush
; void idt_flush(u32 idt_ptr_addr)
idt_flush:
    mov  eax, [esp + 4]
    lidt [eax]
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
