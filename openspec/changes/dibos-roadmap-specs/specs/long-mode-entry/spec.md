## ADDED Requirements

### Requirement: Hand-written mode switch
The kernel SHALL enter 64-bit long mode from the 32-bit Multiboot2 entry point by building its own page tables, enabling PAE, setting `EFER.LME`, enabling paging, and far-jumping to a 64-bit code segment.

#### Scenario: Reaches 64-bit C
- **WHEN** the kernel boots
- **THEN** serial reports that the CPU is in long mode and C code compiled for x86-64 runs

#### Scenario: CPU lacks long mode
- **WHEN** CPUID reports no long-mode support
- **THEN** the kernel prints a clear error on serial and halts instead of attempting the switch

### Requirement: Identity-mapped bootstrap
Before the memory manager exists, the kernel SHALL map enough physical memory (identity) to continue executing, console MMIO, and the Multiboot2 info structure.

#### Scenario: Post-switch console
- **WHEN** paging is enabled
- **THEN** serial and VGA output keep working without a fault

### Requirement: Exit criterion preserved
All Phase 2 interrupt and exception behaviour SHALL continue to hold in long mode, with register names and widths reported as 64-bit.

#### Scenario: Divide error in long mode
- **WHEN** the divide-by-zero probe runs in long mode
- **THEN** the panic shows `Divide Error`, the faulting RIP, 64-bit register dump and a backtrace
