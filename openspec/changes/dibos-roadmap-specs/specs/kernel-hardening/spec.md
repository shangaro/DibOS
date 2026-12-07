## ADDED Requirements

### Requirement: Loadable kernel modules
The kernel SHALL load a relocatable module, resolve its symbols against an exported kernel symbol table, run its init function, and unload it.

#### Scenario: Load and unload
- **WHEN** a module is loaded and then unloaded
- **THEN** its init and exit functions run once each and its memory is freed

#### Scenario: Unresolved symbol
- **WHEN** a module references an unexported symbol
- **THEN** loading fails with the symbol name and the kernel is unaffected

### Requirement: Clean power control
The kernel SHALL shut down and reboot the machine through ACPI.

#### Scenario: Shutdown
- **WHEN** the shutdown command runs
- **THEN** QEMU exits without being killed

### Requirement: Memory protection policy
No kernel or user page SHALL be simultaneously writable and executable; the kernel SHALL enable SMEP and SMAP where the CPU supports them; and the kernel image SHALL be loaded at a randomized offset (KASLR).

#### Scenario: W^X
- **WHEN** the kernel audits its page tables
- **THEN** it finds no writable-and-executable mapping

#### Scenario: Kernel executes user page
- **WHEN** the kernel attempts to execute or access user memory outside a sanctioned copy routine
- **THEN** the CPU faults and the kernel reports it

#### Scenario: KASLR
- **WHEN** the kernel boots twice
- **THEN** the reported kernel base differs between boots

### Requirement: Stack overflow detection
Kernel stacks SHALL be protected by guard pages and functions SHALL use stack canaries.

#### Scenario: Overflow
- **WHEN** a thread overruns its kernel stack
- **THEN** a fault naming the stack guard is reported instead of silent corruption of an adjacent stack

### Requirement: Sampling profiler
The kernel SHALL sample instruction pointers on the timer and report a symbolized histogram.

#### Scenario: Hot loop
- **WHEN** a known busy function runs for one second
- **THEN** it is the top entry in the report
