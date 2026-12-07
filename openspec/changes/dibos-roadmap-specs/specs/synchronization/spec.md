## ADDED Requirements

### Requirement: Spinlocks
The kernel SHALL provide spinlocks that disable local interrupts while held and restore the prior interrupt state on release.

#### Scenario: Timer IRQ while locked
- **WHEN** a timer interrupt arrives while a spinlock is held
- **THEN** the handler does not run until the lock is released, so it cannot deadlock against its holder

### Requirement: Blocking primitives
The kernel SHALL provide mutexes, counting semaphores and condition variables that block the calling thread instead of spinning.

#### Scenario: Mutual exclusion
- **WHEN** ten threads each increment a shared counter one million times under a mutex
- **THEN** the final value is exactly 10 000 000, on every run across at least 20 consecutive runs

#### Scenario: Condition wait
- **WHEN** a thread waits on a condition variable and another signals it after changing the predicate
- **THEN** the waiter resumes holding the mutex and observes the new state

### Requirement: Misuse detection
A mutex unlocked by a non-owner or locked recursively SHALL be reported as a kernel error.

#### Scenario: Wrong-owner unlock
- **WHEN** a thread unlocks a mutex it does not hold
- **THEN** the kernel reports it with the offending thread and panics in debug builds
