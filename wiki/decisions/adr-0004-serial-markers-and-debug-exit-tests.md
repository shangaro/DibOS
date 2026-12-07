---
title: "ADR-0004: Tests report through serial markers and QEMU's debug-exit device"
type: decision
status: proposed
date: 2026-12-07
tags: [dibos, decision, testing, qemu]
---

# ADR-0004: Tests report through serial markers and QEMU's debug-exit device

Source: `openspec/changes/dibos-roadmap-specs/design.md`, decisions D4 and D5. Status stays
`proposed` until the learner confirms it and it is implemented.

## Plain-language summary

A test needs the kernel to report pass or fail to the script that started it. Today the
kernel prints a phrase and then sleeps forever, so the script waits 25 seconds and
kills it. We make the kernel print its detail to the serial port as before, and then also
tell QEMU to quit immediately with a pass or fail exit code.

## Context

- `make test` waits out the full 25-second timeout every time.
- A kernel panic and a slow boot look the same: no marker appeared.
- Later phases need stress tests (100,000 allocations, ten threads counting to a
  million) that must not run on every ordinary boot.

## Decision

1. Add `-device isa-debug-exit,iobase=0xf4,iosize=0x04` to the QEMU command line used by
   tests. A test build writes a value to port `0xF4` after printing its verdict, and
   QEMU exits at once with a status the script can read.
2. Detail stays in serial markers (`DIBOS_BOOT_OK`, `DIBOS_PHASE2_OK`, …); a test decides
   only from the serial text and the exit status.
3. Shared test helpers live in `scripts/lib-test.sh` (boot, capture, `check`,
   `check_absent`), lifted from `scripts/test-phase2.sh`.
4. Stress tests are separate kernel builds chosen at compile time (`-DDIBOS_TEST=heap`),
   producing a separate ISO per test. The default ISO stays the boot-OK ISO, so `make test`
   and "main stays green" are unaffected.

## Rationale

- Immediate exit removes the 25-second wait and makes a panic a hard failure.
- A full in-kernel test framework with a registry was rejected as premature; one marker
  per behaviour matches what the existing scripts do.
- Passing the test name on the Multiboot command line was rejected for now; the
  compile-time flag is simpler until userland exists.

## Consequences

**Gained:** fast, uniform tests across all ten phases, making "write the test first"
practical.

**Given up:** one extra ISO build per stress test (objects are shared, so only `kmain`
differs).

## Revisit if

A test needs to choose its behaviour at run time, for example once programs can take
command-line arguments.

Related: [[adr-0003-32bit-interrupts-before-long-mode]] · [[phase-01-boot]]
