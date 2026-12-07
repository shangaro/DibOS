## ADDED Requirements

### Requirement: ELF64 program loading
The kernel SHALL load a separately compiled static ELF64 executable by mapping its loadable segments with permissions matching their flags, and SHALL reject malformed or unsupported images.

#### Scenario: Valid binary
- **WHEN** a valid ELF64 binary is executed
- **THEN** it starts at its entry point in ring 3 with a user stack

#### Scenario: Malformed image
- **WHEN** the image has a bad magic, wrong machine, or segments overlapping kernel space
- **THEN** exec fails with an error and the caller survives

### Requirement: Process lifecycle
The kernel SHALL support `fork`, `exec`, `exit` and `wait`, with a process owning an address space, a descriptor table and a parent link.

#### Scenario: Fork and wait
- **WHEN** a process forks and the child exits with status 7
- **THEN** the parent's `wait` returns the child's pid and status 7

#### Scenario: Orphan and zombie
- **WHEN** a parent exits before its child, or a child exits before being waited on
- **THEN** the child is re-parented, respectively kept as a zombie, and resources are freed once reaped

### Requirement: Minimal userspace C library
A freestanding userspace library SHALL wrap the syscalls and provide string and basic I/O helpers.

#### Scenario: Hello from userland
- **WHEN** a program built against the library prints a line with `write`
- **THEN** the line appears on serial
