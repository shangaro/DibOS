## ADDED Requirements

### Requirement: Physical frame allocator
The kernel SHALL build a physical frame allocator from the Multiboot2 memory map, never handing out reserved regions, the kernel image, or the Multiboot2 info structure.

#### Scenario: Map parsing
- **WHEN** the kernel boots with 128 MiB
- **THEN** it reports total and free frames consistent with the memory map

#### Scenario: Reserved memory is protected
- **WHEN** frames are allocated until exhaustion
- **THEN** none overlaps the kernel image, the boot info, or a non-available region

#### Scenario: Exhaustion
- **WHEN** no frame is free
- **THEN** allocation returns a failure value rather than corrupting state

### Requirement: Buddy allocation
The allocator SHALL support allocating and freeing power-of-two runs of contiguous frames and coalesce freed buddies.

#### Scenario: Coalescing
- **WHEN** all frames are allocated individually and then freed
- **THEN** a maximum-order block can be allocated again
