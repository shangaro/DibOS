## ADDED Requirements

### Requirement: Kernel threads
The kernel SHALL create threads each with its own kernel stack and switch between them by saving and restoring callee-saved registers and the stack pointer.

#### Scenario: Two threads interleave
- **WHEN** two threads each print a distinct character in a loop
- **THEN** both characters appear interleaved on serial without a crash

#### Scenario: Thread exit
- **WHEN** a thread's entry function returns
- **THEN** the thread is reclaimed and its stack freed

### Requirement: Preemptive scheduling
A timer interrupt SHALL preempt the running thread and select the next runnable thread; the first policy is round-robin and the final policy is a multilevel feedback queue.

#### Scenario: Busy loop does not starve others
- **WHEN** one thread spins forever
- **THEN** other runnable threads still run

#### Scenario: MLFQ favours interactive threads
- **WHEN** a CPU-bound thread and a thread that sleeps frequently are both runnable
- **THEN** the frequently sleeping thread's wake-to-run latency stays below one full CPU-bound quantum

### Requirement: Safe re-entry
The scheduler SHALL NOT be re-entered from within itself or from a nested interrupt handler.

#### Scenario: Interrupt during switch
- **WHEN** a timer tick arrives during a context switch
- **THEN** it is deferred and the switch completes intact

### Requirement: Sleep and wake
Threads SHALL be able to block on a wait queue and be woken individually or all at once, and sleep for a duration measured in timer ticks.

#### Scenario: Timed sleep
- **WHEN** a thread sleeps for 100 ticks
- **THEN** it does not run again before 100 ticks have elapsed and does run soon after
