---
title: Learning state
type: learner-profile
tags: [dibos, learning, profile]
updated: 2026-12-07
---

# Learning state

This is the vault's record of **the learner**, not of the code. It says what has been
understood and what has only been shown. Agents read it at the start of every session
and update it at the end.

## Who is learning

- **No prior computer-science experience.** Any term, however basic ("stack", "pointer",
  "compile"), may be unknown.
- **Goal of DibOS:** learn how operating systems work by building one, picking up the
  underlying concepts and techniques alongside the practical work.
- **Consequence:** a working feature is not the deliverable. *Understanding the feature
  is.* A phase is not finished until the learner can explain its main ideas and has
  broken and fixed something in it personally.

## Rules for agents

1. **Define every term on first use**, in plain words, with an everyday comparison, and
   add it to [[glossary]]. Do not assume a term is known because it was used before.
2. **Never record a concept as understood unless the learner did something.** Code the
   agent wrote, or an explanation the agent gave, is `shown` at most. Only the learner's
   own prediction, experiment, explanation or code moves a concept up.
3. **Prefer making the learner do the step** (predict, change one line, run it, say what
   happened) over delivering the finished result. Explain *why*, then ask.
4. **Write the evidence down:** date, what the learner did, what they said or found.
5. **Record confusion honestly.** A concept the learner said they do not follow goes in
   the Confusions log, not into a smoothed-over note.
6. Do not write concept notes that assume knowledge missing from the glossary.

## Levels

| Level | Meaning | Who can move it up |
|---|---|---|
| `shown` | Agent explained or wrote it; learner has not yet engaged | (starting point) |
| `tried` | Learner predicted an outcome and ran an experiment | Learner's own run |
| `explained` | Learner explained it back in their own words, correctly | Learner |
| `built` | Learner wrote or changed code in this area themselves | Learner |

## Phase 0–1 concepts

All start at `shown`, because the Phase 0–1 code was written by an agent and the
learner reported not having learned from it (review, 2026-12-07). Study material:
[[phase-01-explained-from-zero]].

| Concept | Level | Evidence | Next step |
|---|---|---|---|
| What an OS and a kernel are | shown | – | Explain it back in two sentences |
| Boot chain (firmware → GRUB → kernel) | shown | – | Draw it from memory; check answers in the note |
| Bits, bytes, hex, addresses | shown | – | Convert `0xB8000` and `0x100000` by hand |
| CPU registers, stack, `ESP`/`EBP` | shown | – | Experiment E2 |
| Multiboot2 header, magic, checksum | tried | E1 (2026-12-07): predicted compile error, wrong; saw the header check pass without `KEEP` and fail with `--gc-sections`. Run by agent | Experiment E3 |
| Linker script, sections, `kernel_end` | tried | E1 (2026-12-07), as above: learned that the linker only drops unused sections when asked (`--gc-sections`). Not yet explained back | Explain in your own words why `KEEP` exists and why it mattered less than the notes claimed |
| Freestanding vs hosted C | shown | – | Answer check question 1 |
| Memory-mapped vs port I/O | shown | – | Answer check question 3 |
| Serial port: baud, DLAB, loopback | shown | – | Experiment E4 |
| VGA text mode | shown | – | Find where a cell's colour byte is built in `vga.c` |
| Cross-compiler vs host `gcc` | shown | – | Run `make info` and read the output |
| Test marker and timeout | shown | – | Experiment E5 |

## Experiments queue

Defined in [[phase-01-explained-from-zero]] section 5. Record results here after each.

| Experiment | Prediction | What actually happened | Date |
|---|---|---|---|
| E1 remove `KEEP` | Compile error (predicted 2026-12-07, before running) | **Prediction was wrong.** Ran in Codespace (2026-12-07, run by agent, learner watched the output): no compile error and no failure at all. Build, `grub-file` check and `DIBOS_BOOT_OK` all passed, because the Makefile has no `--gc-sections`. Follow-up E1b: with `-Wl,--gc-sections` added and `KEEP` still removed, the `grub-file` header check failed and the build stopped. | 2026-12-07 |
| E2 remove `mov esp` | | | |
| E3 break checksum | | | |
| E4 serial divisor | | | |
| E5 add own print line | | | |

## Confusions log

Append anything the learner did not follow, in their words if possible. An agent resolves
an entry by writing a glossary or concept note, then notes it here.

| Date | What was unclear | Resolved by |
|---|---|---|
| 2026-12-07 | Phase 0–1 "taught nothing": the work was delivered finished, with no prediction or experiment by the learner | [[glossary]], [[phase-01-explained-from-zero]], experiments E1–E5 |
| 2026-12-07 | Explaining `KEEP`: learner got the idea that the header is for the bootloader, not the kernel (so nothing in the kernel refers to it). Two slips: thought that with garbage collection *off* the linker keeps only what is marked `KEEP` (it keeps *everything*); and called the magic number "a memory address" (it is an ID value GRUB searches for, not a location) | Corrected in conversation; learner to restate: with `--gc-sections` on and `KEEP` removed, what happens and why |

## Phase 2 onward

Before each phase, the agent adds its concepts to the table above at level `shown`,
and the phase's note names which of them the learner is to do by hand. See
[[phase-02-interrupts]] (tasks 1–7 were designed for the learner to write).
