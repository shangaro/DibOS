---
title: Wrap-Up Protocol
type: protocol
tags: [dibos, protocol, agent]
updated: 2026-09-16
---

# Wrap-Up Protocol

What must happen before a DibOS work session is considered finished. Skipping this is
how a vault rots into a folder of stale files.

## Steps

1. **Leave the build green.** `make test` passes, or the session log says exactly why
   it does not and what the next step is.

2. **Update the active phase note** — the `## Log` section gets what was built, and
   the `## Traps` section gets anything that wasted time.

3. **Abstract the lessons.** Any debugging pain that cost over an hour becomes a note
   in `concepts/`, written so it is useful *without* DibOS context. Test: would this
   note help someone working on a different kernel? If not, rewrite it.

4. **Record decisions.** If a design choice was made that closed off alternatives,
   write an ADR in `decisions/` using `templates/decision-note.md`.

5. **Write a session log** in `sessions/YYYY-MM-DD-<slug>.md` from
   `templates/session-log.md`. Keep it short — it is a breadcrumb, not a transcript.

6. **Update [[learning-state]].** For each concept touched: add it if missing, record
   what the learner *did* (predicted, ran, explained, wrote) with the date, and move its
   level only on that evidence. Log any confusion the learner voiced. Add every new term
   used this session to [[glossary]].

7. **Update [[00-START-HERE]]** if the active phase, last-green-build, or the learner's
   current step changed.

8. **Empty `_staging/`.** Promote drafts to their durable folder or delete them.

9. **Commit and push.**
   ```bash
   git add -A && git commit -m "phase-N: <what changed>" && git push
   ```
   A Codespace is deleted after ~30 days idle. **Unpushed work is not durable work.**
   This step is the one that makes the vault real.

## Link hygiene

Every new note must be reachable. A note nothing links to is a note nobody will find
again — link it from its phase note, or from [[00-START-HERE]] if it is top-level.

Related: [[boot-protocol]]
