---
title: Boot Protocol
type: protocol
tags: [dibos, protocol, agent]
updated: 2026-09-16
---

# Boot Protocol

What an agent (or I) must do at the start of a DibOS work session. Designed to load
the minimum context needed, not everything available.

## Steps

1. **Read [[00-START-HERE]]** — get the active phase. Nothing else from the index.
2. **Read [[learning-state]].** The learner has no prior CS background; this note says
   what they have actually understood and which experiment they are on. Teach from there.
3. **Read the active phase note only** — e.g. [[phase-02-interrupts]]. Do not read
   completed phases unless the current work touches their code.
4. **Read `../ROADMAP.md` for the active phase section only.** The roadmap is the
   single source of truth for *what* to build; the phase note records *what happened*.
   Then read `../openspec/changes/dibos-roadmap-specs/design.md` if the work touches the
   toolchain, test harness, or any phase boundary: it holds decisions the roadmap lacks
   and corrects two roadmap statements.
5. **Check the last session log** in `sessions/` if one exists for the current phase.
   Read at most the newest one.
6. **Verify the build is green** before changing anything:
   ```bash
   make test
   ```
   If it fails, that is the session's first task. Never build new work on a red build.
7. **Check `_staging/`** — if it is non-empty, a previous session ended without
   wrapping up. Resolve those drafts first.

## Context budget

Never load the entire vault into a prompt. Concretely:

- ✅ START-HERE + one phase note + one roadmap section ≈ small
- ❌ `concepts/**` in bulk, all session logs, or the full roadmap — these are token bombs

Pull a concept note only when its specific topic comes up. [[glossary]] is long: look up
a term in it, do not load it whole.

## Authority

- `../ROADMAP.md` outranks any phase note about **what should be built**.
- A phase note outranks the roadmap about **what actually happened**.
- Working code in the repo outranks every note. Notes describe the code; when they
  disagree, the code is right and the note is stale — fix the note.

Related: [[wrap-up-protocol]]
