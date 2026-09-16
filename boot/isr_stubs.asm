; Interrupt entry stubs.
;
; The CPU gives each vector its own entry address, so we need 48 distinct
; labels, but they must all converge on one C function. Two problems make this
; less trivial than it looks:
;
;   1. The vector number is NOT passed to the handler. The CPU only knows which
;      address it jumped to. Each stub therefore pushes its own number.
;
;   2. Only SOME exceptions push an error code (8, 10-14, 17, 21, 29, 30).
;      The others push nothing. If we did not compensate, the stack layout
;      would differ between vectors and one C struct could not describe both.
;      Stubs for non-error vectors push a dummy 0 so the layout is uniform.
;
; The resulting stack layout is documented in include/dibos/regs.h. Read the
; two side by side -- they are one data structure split across two languages,
; and if they ever disagree the kernel will read garbage registers.

extern isr_dispatch

section .text

; ---------------------------------------------------------------------------
; Stub generators
; ---------------------------------------------------------------------------

%macro ISR_NOERR 1
global isr%1
isr%1:
    cli
    push dword 0            ; dummy error code, for a uniform stack layout
    push dword %1           ; vector number
    jmp isr_common
%endmacro

%macro ISR_ERR 1
global isr%1
isr%1:
    cli
    ; The CPU already pushed a real error code -- do not push a dummy.
    push dword %1
    jmp isr_common
%endmacro

; %1 = IRQ line (0-15), %2 = remapped vector number (32-47)
%macro IRQ 2
global irq%1
irq%1:
    cli
    push dword 0
    push dword %2
    jmp isr_common
%endmacro

; ---------------------------------------------------------------------------
; CPU exceptions, vectors 0-31 (Intel SDM Vol. 3A, Table 6-1)
; ---------------------------------------------------------------------------
ISR_NOERR 0     ; #DE Divide Error
ISR_NOERR 1     ; #DB Debug
ISR_NOERR 2     ;     NMI
ISR_NOERR 3     ; #BP Breakpoint
ISR_NOERR 4     ; #OF Overflow
ISR_NOERR 5     ; #BR BOUND Range Exceeded
ISR_NOERR 6     ; #UD Invalid Opcode
ISR_NOERR 7     ; #NM Device Not Available
ISR_ERR   8     ; #DF Double Fault
ISR_NOERR 9     ;     Coprocessor Segment Overrun (386 only)
ISR_ERR   10    ; #TS Invalid TSS
ISR_ERR   11    ; #NP Segment Not Present
ISR_ERR   12    ; #SS Stack-Segment Fault
ISR_ERR   13    ; #GP General Protection Fault
ISR_ERR   14    ; #PF Page Fault
ISR_NOERR 15    ;     reserved
ISR_NOERR 16    ; #MF x87 Floating-Point Error
ISR_ERR   17    ; #AC Alignment Check
ISR_NOERR 18    ; #MC Machine Check
ISR_NOERR 19    ; #XM SIMD Floating-Point Exception
ISR_NOERR 20    ; #VE Virtualization Exception
ISR_ERR   21    ; #CP Control Protection Exception
ISR_NOERR 22
ISR_NOERR 23
ISR_NOERR 24
ISR_NOERR 25
ISR_NOERR 26
ISR_NOERR 27
ISR_NOERR 28
ISR_ERR   29    ; #VC VMM Communication Exception
ISR_ERR   30    ; #SX Security Exception
ISR_NOERR 31    ;     reserved

; ---------------------------------------------------------------------------
; Hardware IRQs, remapped by pic_remap() to vectors 32-47
; ---------------------------------------------------------------------------
IRQ 0,  32      ; PIT timer
IRQ 1,  33      ; PS/2 keyboard
IRQ 2,  34      ; cascade -- never fires; the slave PIC is wired here
IRQ 3,  35      ; COM2
IRQ 4,  36      ; COM1
IRQ 5,  37
IRQ 6,  38      ; floppy
IRQ 7,  39      ; LPT1 / spurious
IRQ 8,  40      ; CMOS RTC
IRQ 9,  41
IRQ 10, 42
IRQ 11, 43
IRQ 12, 44      ; PS/2 mouse
IRQ 13, 45      ; FPU
IRQ 14, 46      ; primary ATA
IRQ 15, 47      ; secondary ATA / spurious

; ---------------------------------------------------------------------------
; Common path: save state, switch to kernel data segments, call C, restore.
; ---------------------------------------------------------------------------
isr_common:
    pusha                       ; EAX ECX EDX EBX ESP EBP ESI EDI
                                ; EDI lands at the lowest address, which is why
                                ; struct registers lists it first after ds.

    mov ax, ds
    push eax                    ; remember the interrupted code's data segment

    mov ax, 0x10                ; kernel data selector -- an interrupt from
    mov ds, ax                  ; ring 3 arrives with user segments loaded, and
    mov es, ax                  ; the kernel must not run on them.
    mov fs, ax
    mov gs, ax

    push esp                    ; argument: struct registers *
    call isr_dispatch
    add esp, 4                  ; cdecl: caller cleans up the argument

    pop eax                     ; restore the original data segment
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    popa
    add esp, 8                  ; discard int_no and err_code
    sti
    iret                        ; pops EIP, CS, EFLAGS (and ESP, SS if ring changed)

section .note.GNU-stack noalloc noexec nowrite progbits
