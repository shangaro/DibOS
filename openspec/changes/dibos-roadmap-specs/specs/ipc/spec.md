## ADDED Requirements

### Requirement: Pipes
The kernel SHALL provide unidirectional byte pipes that block readers when empty and writers when full, and report end-of-file once all writers close.

#### Scenario: Producer and consumer
- **WHEN** one process writes 1 MiB into a pipe and another reads it
- **THEN** the reader receives exactly the bytes written, in order

#### Scenario: Broken pipe
- **WHEN** all readers have closed and a writer writes
- **THEN** the writer receives an error or `SIGPIPE`

### Requirement: Message queues and shared memory
The kernel SHALL provide bounded message queues preserving message boundaries and shared-memory regions mappable into multiple address spaces.

#### Scenario: Shared page
- **WHEN** two processes map the same shared region
- **THEN** a write by one is visible to the other

### Requirement: Signals
The kernel SHALL deliver asynchronous signals to processes, run a user handler on the process's own stack, and resume the interrupted code on handler return.

#### Scenario: Handler runs
- **WHEN** a process installs a handler and is sent a signal
- **THEN** the handler runs once and the process then continues from where it was interrupted

#### Scenario: Uncatchable kill
- **WHEN** a process is sent `SIGKILL`
- **THEN** it terminates regardless of handlers
