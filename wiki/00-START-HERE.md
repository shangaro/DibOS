---
title: START HERE
type: entry-point
tags: [dibos, index]
updated: 2026-09-16
---

# DibOS Vault — Start Here

Durable memory for the DibOS operating system project. This file is deliberately
small: it is a switchboard, not a document.

## If you are an AI agent

Read [[boot-protocol]] first. Then read [[learning-state]] (who the learner is and what
they have actually understood), then only the phase note you are working on.
Do not load the whole vault.

The learner has **no prior computer-science background**: define every term, link
[[glossary]], and never assume a concept is known without evidence in [[learning-state]].

At the end of a work session, follow [[wrap-up-protocol]].

## Current position

- **Active phase:** Phase 2 — Descriptor tables, interrupts, long mode (not started;
  tasks unchecked as of 2026-12-07)
- **Last green build:** Phase 1, `DIBOS_BOOT_OK` on serial (last known; not re-run since 2026-09-16)
- **Full plan:** `../ROADMAP.md` (single source of truth for *what* — never duplicated here)
- **Cross-phase decisions and requirements:** `../openspec/changes/dibos-roadmap-specs/`
  (`design.md` D1–D9, per-capability `specs/`, phase-ordered `tasks.md`). Summarised as
  [[adr-0003-32bit-interrupts-before-long-mode]] and
  [[adr-0004-serial-markers-and-debug-exit-tests]]; the rest is still only in `design.md`.
- **Last session:** [[2026-12-07-phase-0-1-review]]
- **Learner's current step:** run experiments E2–E5 in [[phase-01-explained-from-zero]]
  (E1 done 2026-12-07) before any Phase 2 coding

## Map

| Folder | Holds | Rule |
|---|---|---|
| `phases/` | One note per roadmap phase: what was built, what broke, what it taught | Written *during* the phase |
| `learning-state.md` | What the learner has and has not understood, with evidence | Updated every session |
| `concepts/` | CS lessons; [[glossary]] defines every term from zero | One concept per note |
| `decisions/` | ADRs — why a design choice was made, and what it ruled out | Immutable once accepted |
| `sessions/` | Dated work logs | Append-only, pruned into concepts |
| `protocols/` | How agents and I operate this vault | Rarely changes |
| `templates/` | Note scaffolds | Copy, don't edit |
| `_staging/` | Drafts awaiting review | Must be empty at phase end |

## Phase index

- [[phase-01-boot]] — done
- [[phase-02-interrupts]] — active
- Phases 3–10: created on entry, from `templates/phase-note.md`

## The one rule

If it cost more than an hour to figure out, it becomes a note in `concepts/`
before the day ends. The confusion is the content.
