## ADDED Requirements

### Requirement: Reproducible freestanding build
The build SHALL produce a bootable ISO from a clean checkout using only tools in the devcontainer, compiling the kernel as freestanding code with warnings treated as errors.

#### Scenario: Clean build
- **WHEN** `make` runs on a clean checkout inside the devcontainer
- **THEN** it produces `build/dibos.elf` and `build/dibos.iso` with no compiler warnings
- **AND** the kernel image passes the Multiboot2 validity check

#### Scenario: Toolchain visibility
- **WHEN** `make info` runs
- **THEN** it reports which compiler is active and whether it is a cross-compiler or the host fallback

### Requirement: Serial-marker test protocol
Every test SHALL boot the ISO headlessly in QEMU and decide pass or fail only from text on the serial console (COM1) and, once available, the QEMU exit status.

#### Scenario: Boot assertion
- **WHEN** `make test` runs
- **THEN** it boots headlessly and passes only if `DIBOS_BOOT_OK` appears on serial before the timeout

#### Scenario: Kernel stalls
- **WHEN** the success marker never appears
- **THEN** the test fails after a bounded timeout and prints the captured serial log

### Requirement: Per-phase exit-criterion test
Each roadmap phase SHALL have a `make test-phaseN` target that encodes that phase's exit criterion and is written before the phase's feature work begins.

#### Scenario: Test precedes feature
- **WHEN** a phase starts
- **THEN** its test script exists and fails for the reason the phase is meant to fix

#### Scenario: Phase graduates to CI
- **WHEN** a phase's test passes locally
- **THEN** it is added to the set CI runs, and CI fails if any graduated phase test fails

### Requirement: Green main
`make test` SHALL pass at every commit pushed to `main`.

#### Scenario: Work-in-progress phase
- **WHEN** a phase is unfinished
- **THEN** its incomplete features are disabled behind a compile-time gate so `make test` stays green
