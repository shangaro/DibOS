## ADDED Requirements

### Requirement: Phase gating
A phase SHALL NOT be started until the previous phase's exit-criterion test passes.

#### Scenario: Premature start
- **WHEN** a phase is begun while the previous exit test fails
- **THEN** the work is paused and the earlier failure is addressed first

### Requirement: Phase note
Each phase SHALL have a note in `wiki/phases/` recording its goal, exit criterion, task checklist, traps and a log of sessions, updated before the phase's work is committed.

#### Scenario: Phase wrap-up
- **WHEN** a work session ends
- **THEN** the active phase note is updated and the work is committed and pushed

### Requirement: Concept notes for expensive bugs
Any bug that costs more than an hour SHALL be abstracted into a note under `wiki/concepts/`, written while the confusion is still fresh.

#### Scenario: Triple-fault hunt
- **WHEN** a debugging session exceeds one hour
- **THEN** a concept note capturing the symptom, root cause and detection method is added

### Requirement: Release tags
Each completed phase SHALL be tagged (`v0.1-boot`, `v0.2-interrupts`, `v0.3-memory`, ...).

#### Scenario: Phase complete
- **WHEN** a phase's exit test passes and its note is updated
- **THEN** the commit is tagged and the tag is pushed

### Requirement: Public-safe content
The repository, including the wiki, SHALL contain no credentials or employer-specific material.

#### Scenario: Note authoring
- **WHEN** a note is written
- **THEN** it contains only project-level technical content
