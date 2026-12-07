## ADDED Requirements

### Requirement: Multiboot2 handoff
The kernel SHALL boot from GRUB2 via Multiboot2 and receive the bootloader magic and information pointer on entry.

#### Scenario: Valid handoff
- **WHEN** GRUB loads the ISO
- **THEN** the kernel reports the magic `0x36D76289` as valid
- **AND** reports the Multiboot2 info address and the end of the kernel image

#### Scenario: Wrong bootloader
- **WHEN** the magic value is not `0x36D76289`
- **THEN** the kernel reports the mismatch prominently on the console

### Requirement: Dual console
All console output SHALL go to both the 16550 UART on COM1 and the VGA text buffer; serial is the authoritative channel.

#### Scenario: Headless output
- **WHEN** the kernel prints a message with no display attached
- **THEN** the full message appears on COM1

### Requirement: Boot success marker
After initialization completes without fault, the kernel SHALL print `DIBOS_BOOT_OK` on serial.

#### Scenario: Healthy boot
- **WHEN** all enabled subsystems initialize
- **THEN** `DIBOS_BOOT_OK` is printed and the kernel idles rather than resetting
