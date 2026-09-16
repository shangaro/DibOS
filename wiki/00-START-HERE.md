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

Read [[boot-protocol]] first. Then read only the phase note you are working on.
Do not load the whole vault.

At the end of a work session, follow [[wrap-up-protocol]].

## Current position

- **Active phase:** Phase 2 — Descriptor tables, interrupts, long mode
- **Last green build:** Phase 1, `DIBOS_BOOT_OK` on serial
- **Full plan:** `../ROADMAP.md` (single source of truth — never duplicated here)

## Map

| Folder | Holds | Rule |
|---|---|---|
| `phases/` | One note per roadmap phase: what was built, what broke, what it taught | Written *during* the phase |
| `concepts/` | Abstracted CS lessons, portable beyond DibOS | One concept per note |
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
