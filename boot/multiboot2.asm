; DibOS boot entry.
;
; GRUB2 loads this image because of the Multiboot2 header below. GRUB leaves the
; CPU in 32-bit protected mode with paging OFF and an unknown stack, so the first
; job here is to install a stack we own before touching any C code.
;
; Registers on entry (guaranteed by the Multiboot2 spec):
;   EAX = 0x36D76289  (bootloader magic, proves we were Multiboot2-booted)
;   EBX = physical address of the Multiboot2 information structure

MULTIBOOT2_MAGIC   equ 0xE85250D6
MULTIBOOT2_ARCH    equ 0              ; 0 = i386 32-bit protected mode

section .multiboot_header
align 8
header_start:
    dd MULTIBOOT2_MAGIC
    dd MULTIBOOT2_ARCH
    dd header_end - header_start
    ; Checksum: the four u32 header fields must sum to zero modulo 2^32.
    dd 0x100000000 - (MULTIBOOT2_MAGIC + MULTIBOOT2_ARCH + (header_end - header_start))

    ; Required terminating tag: type 0, flags 0, size 8.
align 8
    dw 0
    dw 0
    dd 8
header_end:

section .bss
align 16
stack_bottom:
    resb 16384                        ; 16 KiB boot stack
stack_top:

section .text
global _start
extern kmain

_start:
    cli
    mov esp, stack_top                ; x86 stacks grow downward, so start at the top
    xor ebp, ebp                      ; terminate the frame-pointer chain for backtraces

    push ebx                          ; kmain(uint32_t magic, uint32_t mb_info)
    push eax                          ; cdecl pushes arguments right-to-left
    call kmain

.hang:
    cli
    hlt
    jmp .hang

; Tell the linker this object does not need an executable stack. Without this
; marker GNU ld assumes the worst and warns; it costs nothing to be explicit.
section .note.GNU-stack noalloc noexec nowrite progbits
