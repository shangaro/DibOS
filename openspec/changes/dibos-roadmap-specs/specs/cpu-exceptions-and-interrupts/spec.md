## ADDED Requirements

### Requirement: Kernel-owned descriptor tables
The kernel SHALL replace the bootloader's GDT with its own flat kernel and (later) user code/data segments and a TSS, and install its own IDT before enabling interrupts.

#### Scenario: Execution continues after GDT load
- **WHEN** the new GDT is loaded and segment registers reloaded
- **THEN** the kernel continues executing and printing

#### Scenario: Interrupts gated on tables
- **WHEN** the IDT or PIC is not yet initialized
- **THEN** interrupts remain disabled

### Requirement: CPU exception delivery
All 32 CPU exception vectors SHALL have a handler that reports the exception by name.

#### Scenario: Divide by zero
- **WHEN** the kernel executes an integer division by zero with interrupts enabled
- **THEN** the serial console shows `KERNEL PANIC`, the text `Divide Error`, the faulting instruction pointer, a register dump, and at least one backtrace frame
- **AND** the VM does not reset

#### Scenario: Double fault
- **WHEN** a fault occurs while delivering another fault
- **THEN** the `#DF` handler runs on its own stack and reports, rather than triple-faulting

### Requirement: Hardware interrupt routing
The kernel SHALL remap the 8259 PIC away from vectors 0–31, acknowledge every real interrupt exactly once, and ignore spurious IRQ7/IRQ15.

#### Scenario: Timer keeps ticking
- **WHEN** the timer is programmed to 100 Hz
- **THEN** ticks continue indefinitely, not only once

#### Scenario: Spurious IRQ
- **WHEN** IRQ7 or IRQ15 fires with the in-service bit clear
- **THEN** no EOI is sent to the controller that did not raise it, and no handler runs

### Requirement: Periodic timer
A periodic timer on IRQ0 SHALL provide a monotonic tick counter at a configurable frequency. The Local APIC timer SHALL replace the PIT as the tick source once the Local APIC is enabled, calibrated against the PIT.

#### Scenario: Tick rate
- **WHEN** 100 Hz is requested
- **THEN** the tick counter advances approximately 100 times per second

### Requirement: Keyboard input
The PS/2 keyboard on IRQ1 SHALL translate scancodes and echo typed characters to the serial console.

#### Scenario: Typed key
- **WHEN** a key is pressed
- **THEN** the corresponding character appears on serial

### Requirement: Panic diagnostics
`panic()` SHALL print a message, a register dump, and a stack backtrace to serial, then halt with interrupts disabled.

#### Scenario: Backtrace survives optimization
- **WHEN** the kernel is built with optimization
- **THEN** backtraces still contain frames, because frame pointers are preserved
