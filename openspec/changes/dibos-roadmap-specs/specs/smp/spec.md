## ADDED Requirements

### Requirement: Multi-core bring-up
The kernel SHALL discover CPUs from the ACPI MADT, start each application processor with INIT/SIPI, and bring it to the same long-mode kernel environment as the boot processor.

#### Scenario: Four CPUs online
- **WHEN** QEMU runs with `-smp 4`
- **THEN** serial reports four CPUs online, each with a distinct APIC id

#### Scenario: Single CPU
- **WHEN** QEMU runs with `-smp 1`
- **THEN** the kernel boots and runs normally

### Requirement: Per-CPU state
Each CPU SHALL have private data, its own kernel stack and a run queue, reachable through a per-CPU base register without a global lookup.

#### Scenario: Current CPU identity
- **WHEN** code on any CPU asks for its CPU id
- **THEN** it gets its own id

### Requirement: Load balancing
An idle CPU SHALL steal runnable threads from another CPU's queue.

#### Scenario: Imbalance
- **WHEN** all threads start on one CPU
- **THEN** within one second the other CPUs have run some of them

### Requirement: Cross-CPU TLB coherence
Changes to a mapping that other CPUs may have cached SHALL be followed by an inter-processor interrupt that invalidates their entries before the old frame is reused.

#### Scenario: Unmap while another CPU runs
- **WHEN** a page is unmapped and its frame reused while another CPU previously accessed it
- **THEN** that CPU can no longer reach the old contents

### Requirement: Correctness and scalability
Synchronization guarantees SHALL be unchanged on multiple CPUs and throughput SHALL scale beyond one core.

#### Scenario: Mutex stress on four CPUs
- **WHEN** the ten-thread, ten-million-increment mutex test runs on four CPUs
- **THEN** the final value is exactly 10 000 000

#### Scenario: Throughput
- **WHEN** a CPU-bound parallel workload runs on four CPUs versus one
- **THEN** the four-CPU run completes measurably faster
