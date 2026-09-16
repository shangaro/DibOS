#!/usr/bin/env bash
# Runs once when the Codespace is created.
set -euo pipefail

echo "=============================================="
echo " DibOS Codespace"
echo "=============================================="
chmod +x scripts/*.sh 2>/dev/null || true

for t in nasm qemu-system-i386 grub-mkrescue xorriso gdb; do
    if command -v "$t" >/dev/null 2>&1; then
        echo "  ok      $t"
    else
        echo "  MISSING $t"
    fi
done

if command -v i686-elf-gcc >/dev/null 2>&1; then
    echo "  ok      i686-elf-gcc (cross toolchain)"
else
    echo "  note    i686-elf-gcc not built yet - using 'gcc -m32' fallback."
    echo "          Run 'make toolchain' when convenient (~30-45 min, one time)."
fi

cat <<'EOF'

Next steps:
  make            build kernel + bootable ISO
  make run        boot it (serial console on your terminal; Ctrl-A X to quit)
  make test       headless boot assertion

There is no display in a Codespace - COM1 serial is the console.
Learning notes live in wiki/ and are a real Obsidian vault.
EOF
