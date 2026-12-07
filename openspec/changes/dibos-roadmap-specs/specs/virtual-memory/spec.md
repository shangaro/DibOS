## ADDED Requirements

### Requirement: Higher-half kernel
The kernel SHALL execute from virtual addresses at and above `0xFFFFFFFF80000000`, and the low identity mapping SHALL be removed after the switch.

#### Scenario: Linked address
- **WHEN** the kernel reports its own symbol addresses
- **THEN** they are in the higher half

#### Scenario: Identity map gone
- **WHEN** code dereferences a low physical-looking address that is not deliberately mapped
- **THEN** a page fault occurs

### Requirement: Page-fault reporting
A page fault SHALL print the faulting virtual address (from CR2), the error code decoded into present/write/user/instruction-fetch, and the faulting instruction pointer.

#### Scenario: Unmapped write
- **WHEN** the kernel writes to an unmapped address
- **THEN** the report names that address and states the page was not present

### Requirement: Per-address-space page tables
The kernel SHALL create, switch between, and destroy independent address spaces, sharing the kernel half across all of them.

#### Scenario: Isolation
- **WHEN** two address spaces map different frames at the same user virtual address
- **THEN** each reads only its own contents

### Requirement: TLB coherence
Any change to a live mapping SHALL invalidate the affected TLB entry before the old translation can be used again.

#### Scenario: Remap
- **WHEN** a mapped page is remapped to another frame
- **THEN** the next access observes the new frame

### Requirement: Demand paging
Anonymous user regions SHALL be backed by frames lazily on first access, and copy-on-write groundwork SHALL mark shared pages read-only with a reference count.

#### Scenario: First touch
- **WHEN** a lazily mapped page is first accessed
- **THEN** a frame is allocated, zeroed, mapped, and the access retries successfully
