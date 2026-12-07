---
title: "2026-12-07 — phase 0–1 review and vault repair"
type: session
phase: 2
date: 2026-12-07
tags: [dibos, session, review]
---

# 2026-12-07 — phase 0–1 review and vault repair

**Phase:** 2 (not started; no kernel code changed) · **Build at end of session:** not run

## Done

- Reviewed Phase 0–1 against the code. Learner reported learning nothing from them.
- Found the vault had not been used for capture since the scaffold commits of
  2026-09-16: `sessions/` empty, Phase 2 log empty, no record of the openspec plan.
- Wrote [[glossary]], [[phase-01-explained-from-zero]] and [[learning-state]], aimed at a
  reader with no CS background, and recorded the learner's actual level honestly.
- Wrote [[adr-0003-32bit-interrupts-before-long-mode]] and
  [[adr-0004-serial-markers-and-debug-exit-tests]] from `design.md` (D1, D2, D4, D5).
- Linked the openspec change from START-HERE, the protocols and agent instructions.

## Found, not fixed

- Experiment E1 run in Codespace `dibos-e1` (new, created this session under `shangaro`,
  24 h retention, stopped afterwards). The pre-existing Codespace was gone (idle deletion).
  Result: removing `KEEP()` changed nothing; with `-Wl,--gc-sections` the header check
  failed. The Phase 1 "traps hit" claim was corrected; see [[phase-01-boot]].
- `.devcontainer/devcontainer.json` now has the `sshd` feature so `gh codespace ssh` works.
  Without it the container has no SSH server and agents cannot run commands there.
- Local Windows builds: Podman client has no connection configured and the corporate proxy
  blocks Ubuntu package mirrors, so the local container build does not work. Use a Codespace.
- `wiki/decisions/adr-0001-in-repo-vault.md` line 37 names an employer product, against the
  repo's no-employer-material rule. Pre-existing; not changed.
- `openspec/changes/dibos-roadmap-specs/` still holds the only record of D3 (APIC split),
  D6–D9 (dependency order, `syscall`, filesystem order, hardening order). Write ADRs for
  them when those phases start.
- `ROADMAP.md` still says "host can `ping` DibOS"; `design.md` shows QEMU user
  networking cannot do that. Correct it when Phase 8 begins.
- The Phase 1 "Traps hit" list was written by the agent, not found by the learner.
- `scripts/Containerfile.dev` and `scripts/dibos.ps1` are untracked and undocumented in
  the wiki.
- Committed and pushed to branch `vault/learning-state` (not merged to `main`).

## Promoted to concepts

- [[glossary]], [[phase-01-explained-from-zero]]

## Next session starts with

- Learner runs experiments E2–E5 (E1 is done) and writes the prediction before looking at results.
- Then check the learner can answer the six questions in [[phase-01-explained-from-zero]].
- Only after that, begin Phase 2 task 1, with the learner writing the GDT code.
