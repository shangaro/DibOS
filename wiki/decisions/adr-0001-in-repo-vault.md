---
title: "ADR-0001: The learning vault lives inside the DibOS repo"
type: decision
status: accepted
date: 2026-09-16
tags: [dibos, decision, memory, codespaces]
---

# ADR-0001: The learning vault lives inside the DibOS repo

## Context

DibOS is developed in GitHub Codespaces, and the project's real output is not just a
kernel — it is durable understanding. That needs a memory store. Three options existed:

1. Reuse the existing `AI-Agent-Vault` (local Obsidian vault, corporate engineering memory)
2. Reuse `C:\Dev\obsidian_vaults` (the human vault)
3. A new vault as a folder inside this repository

The constraint that decides it: **a Codespace is not durable storage.** Codespaces are
deleted after roughly 30 days of inactivity, and anything not committed and pushed is
lost with them. "Hosting the memory on the Codespace" is only meaningful if that memory
is itself a git repository.

## Decision

The vault is `wiki/`, a directory in this repository. It is a genuine Obsidian vault —
open the folder directly in Obsidian after cloning.

## Consequences

**Gained:**
- Durable by the same mechanism as the code: `git push`. Survives Codespace deletion.
- Reachable from inside the Codespace, where the work actually happens.
- Notes and the code they describe move in the same commit, so they cannot drift apart
  across branches.
- Clean separation from corporate memory. `AI-Agent-Vault` stays scoped to Camtrade,
  Link and CGP work; a personal learning project does not pollute that graph.
- Public alongside the repo, which is appropriate for a learning project.

**Given up:**
- No cross-linking into `AI-Agent-Vault` — the graphs are separate. Accepted: the
  domains genuinely do not overlap.
- A second vault profile to maintain. Mitigated by registering `config.dibos` in
  `~/.obsidian-wiki/`, so the existing `wiki-*` skills work via `wiki-switch`.
- Vault contents are public if the repo is public. Therefore: **no credentials, no
  employer-specific material, ever.**

## Enforcement

[[wrap-up-protocol]] step 8 requires a commit and push at the end of every session.
That step is what makes this decision true rather than merely intended.
