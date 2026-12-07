## ADDED Requirements

### Requirement: Ring-3 execution
User code SHALL run at privilege level 3 with user-accessible mappings only for its own pages; kernel memory SHALL NOT be readable or writable from ring 3.

#### Scenario: Kernel memory access from user mode
- **WHEN** a user program reads or writes a kernel address
- **THEN** the process is terminated with a reported fault and the kernel keeps running

### Requirement: System call entry and exit
User code SHALL invoke the kernel through `syscall`, the kernel SHALL switch to a per-thread kernel stack on entry and return with `sysret`, and the ABI (number and argument registers, return value, preserved registers) SHALL be documented.

#### Scenario: write and exit
- **WHEN** a user program calls `write(1, buf, n)` then `exit(0)`
- **THEN** the bytes appear on serial and the process is reaped with status 0

#### Scenario: Unknown syscall
- **WHEN** a user program issues an undefined syscall number
- **THEN** it receives an error return and continues

### Requirement: Hostile-pointer validation
Every pointer and length received from user space SHALL be validated as lying in the caller's user mapping, with the full range checked and overflow rejected, before the kernel dereferences it.

#### Scenario: Kernel pointer as argument
- **WHEN** `write` is called with a buffer pointing into kernel space
- **THEN** it fails with an error code and the kernel does not fault or leak data

#### Scenario: Range wraps
- **WHEN** a buffer's start plus length overflows the address space or crosses into kernel space
- **THEN** the call is rejected

#### Scenario: Unmapped user buffer
- **WHEN** a valid-looking user pointer is unmapped
- **THEN** the call returns an error instead of panicking the kernel
