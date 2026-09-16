#!/usr/bin/env bash
# Boot DibOS headlessly and assert the kernel reached its success marker.
# This is the whole regression suite for Phase 1: if the ISO boots and prints
# DIBOS_BOOT_OK on COM1, the multiboot handshake, stack, linker script,
# VGA driver and UART all worked.
set -euo pipefail

ISO="${1:-build/dibos.iso}"
MARKER="DIBOS_BOOT_OK"
TIMEOUT="${DIBOS_TEST_TIMEOUT:-25}"
LOG="$(mktemp)"
trap 'rm -f "$LOG"' EXIT

if [[ ! -f "$ISO" ]]; then
    echo "FAIL: $ISO not found - run 'make iso' first" >&2
    exit 1
fi

echo "==> booting $ISO (timeout ${TIMEOUT}s)"

# QEMU never exits on its own here (the kernel halts in a hlt loop), so the
# timeout terminating it is the expected path, not an error.
set +e
timeout --foreground "$TIMEOUT" \
    qemu-system-i386 \
        -cdrom "$ISO" \
        -m 128M \
        -display none \
        -no-reboot \
        -serial file:"$LOG" \
        -monitor none
set -e

echo "==> serial output"
echo "--------------------------------------------------"
cat "$LOG" || true
echo "--------------------------------------------------"

if grep -q "$MARKER" "$LOG"; then
    echo "PASS: found '$MARKER' on serial console"
    exit 0
fi

echo "FAIL: '$MARKER' never appeared on serial console" >&2
exit 1
