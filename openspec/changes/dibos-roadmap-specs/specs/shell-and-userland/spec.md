## ADDED Requirements

### Requirement: Shell command execution
`dsh` SHALL read a line from the terminal, run the named program via fork and exec, and wait for it, supporting pipelines, `<` `>` `>>` redirection, environment variables and `cd`.

#### Scenario: Pipeline with redirection
- **WHEN** the user enters `ls /bin | cat > out.txt`
- **THEN** `out.txt` contains the listing of `/bin`

#### Scenario: Unknown command
- **WHEN** the command is not found
- **THEN** the shell prints an error and returns to the prompt

### Requirement: Job control
The shell SHALL support background jobs and sending signals to foreground and background process groups.

#### Scenario: Interrupt foreground
- **WHEN** the user presses Ctrl-C during a foreground program
- **THEN** that program terminates and the shell survives

### Requirement: Core utilities
The system SHALL provide `ls`, `cat`, `echo`, `ps`, `kill`, `mkdir`, `rm` and `cp`.

#### Scenario: File lifecycle
- **WHEN** the user runs `mkdir d`, `echo hi > d/f`, `cp d/f d/g`, `cat d/g`, `rm d/f d/g`
- **THEN** each succeeds and `cat` prints `hi`

### Requirement: Terminal line discipline
The terminal SHALL provide line editing with backspace and echo, delivering whole lines to readers.

#### Scenario: Backspace
- **WHEN** the user types `ecx`, backspace, `ho a`
- **THEN** the program receives `echo a`

### Requirement: Bootable disk image
A single command SHALL build a bootable disk image containing the kernel, `dsh` and the utilities, and boot it to a prompt on serial.

#### Scenario: Persistence
- **WHEN** a file is written from the DibOS prompt and the VM is rebooted
- **THEN** the file is still present
