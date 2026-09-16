#!/usr/bin/env bash
# Phase 2 exit criterion.
#
# Written BEFORE the feature, on purpose: it is the concrete definition of done
# for the interrupts phase. It is EXPECTED TO FAIL until kernel/gdt.c, idt.c,
# isr.c and pic.c are implemented and DIBOS_INTERRUPTS_READY is set to 1.
#
# CI does not run this -- only `make test` gates the build. Run it yourself:
#     make test-phase2
set -uo pipefail

ISO="${1:-build/dibos.iso}"
TIMEOUT="${DIBOS_TEST_TIMEOUT:-25}"
LOG="$(mktemp)"
trap 'rm -f "$LOG"' EXIT

if [[ ! -f "$ISO" ]]; then
    echo "FAIL: $ISO not found - run 'make iso' first" >&2
    exit 1
fi

echo "==> booting $ISO for Phase 2 checks (timeout ${TIMEOUT}s)"
timeout --foreground "$TIMEOUT" \
    qemu-system-i386 -cdrom "$ISO" -m 128M -display none -no-reboot \
        -serial file:"$LOG" -monitor none >/dev/null 2>&1

echo "==> serial output"
echo "--------------------------------------------------"
cat "$LOG" 2>/dev/null || true
echo "--------------------------------------------------"

fail=0
check() {
    local label="$1" pattern="$2"
    if grep -qi -- "$pattern" "$LOG" 2>/dev/null; then
        printf '  PASS  %s\n' "$label"
    else
        printf '  FAIL  %s\n' "$label"
        fail=1
    fi
}
check_absent() {
    local label="$1" pattern="$2"
    if grep -qi -- "$pattern" "$LOG" 2>/dev/null; then
        printf '  FAIL  %s\n' "$label"
        fail=1
    else
        printf '  PASS  %s\n' "$label"
    fi
}

echo "==> Phase 2 exit criteria"
check_absent "GDT implemented"                  "\[gdt \] NOT IMPLEMENTED"
check_absent "IDT implemented"                  "\[idt \] NOT IMPLEMENTED"
check_absent "PIC remapped"                     "\[pic \] NOT IMPLEMENTED"
check_absent "PIT implemented"                  "\[pit \] NOT IMPLEMENTED"
check_absent "keyboard implemented"             "\[kbd \] NOT IMPLEMENTED"
check        "interrupts enabled"               "DIBOS_PHASE2_OK"
check        "CPU exception was delivered"      "KERNEL PANIC"
check        "exception identified correctly"   "Divide Error"
check        "faulting EIP reported"            "eip       :"
check        "backtrace produced at least one frame" "  #0  0x"

echo
if [[ $fail -eq 0 ]]; then
    echo "PASS: Phase 2 exit criterion met."
    echo "      Tag it:  git tag -a v0.2-interrupts -m 'Phase 2 complete'"
    exit 0
fi

cat <<'EOF'
FAIL: Phase 2 is not complete yet. This is expected while you are working.

Order of attack (each step is independently testable):
  1. kernel/gdt.c       gdt_set_entry + gdt_init, then call gdt_flush
  2. kernel/idt.c       idt_set_gate + idt_init, then call idt_flush
  3. kernel/isr.c       isr_dispatch: spurious check, handler, EOI, panic
  4. kernel/pic.c       pic_remap, pic_send_eoi, masks, pic_get_isr
  5. kernel/kmain.c     set DIBOS_INTERRUPTS_READY to 1
  6. kernel/pit.c       pit_init + unmask IRQ0
  7. kernel/keyboard.c  keyboard_handler + unmask IRQ1

Debugging a triple fault (QEMU silently reboots):
  qemu-system-i386 -cdrom build/dibos.iso -d int,cpu_reset -display none -serial stdio

Notes: wiki/phases/phase-02-interrupts.md
EOF
exit 1
