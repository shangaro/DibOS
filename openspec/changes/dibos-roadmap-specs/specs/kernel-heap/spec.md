## ADDED Requirements

### Requirement: General-purpose heap
The kernel SHALL provide `kmalloc`/`kfree` returning aligned, non-overlapping blocks and growing by requesting frames and mappings on demand.

#### Scenario: Stress
- **WHEN** 100 000 randomly sized blocks are allocated and freed in random order in a loop
- **THEN** no block's contents are corrupted by another allocation and, after all frees, heap usage returns to its starting level

#### Scenario: Bounds reporting
- **WHEN** the kernel reports memory layout
- **THEN** `kernel_end` and the heap start and end are shown correctly

### Requirement: Invalid free detection
Freeing a pointer twice or one that was never allocated SHALL be detected and reported rather than silently corrupting the heap.

#### Scenario: Double free
- **WHEN** the same pointer is freed twice
- **THEN** the kernel reports it and does not add the block to the free list again

### Requirement: Slab allocation
The kernel SHALL provide fixed-size object caches with constant-time allocate and free.

#### Scenario: Object reuse
- **WHEN** an object is freed and another of the same cache allocated
- **THEN** no new frames are requested
