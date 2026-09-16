# DibOS build system
#
#   make            build kernel ELF + bootable ISO
#   make run        boot in QEMU, serial on stdio, no display (Codespaces-safe)
#   make debug      same, but frozen at reset waiting for GDB on :1234
#   make gdb        attach GDB to a `make debug` session
#   make test       headless boot assertion used by CI
#   make toolchain  build the i686-elf cross-compiler (~30-45 min, one time)
#   make clean

# ---------------------------------------------------------------------------
# Toolchain selection
#
# A real cross-compiler is the correct answer: the host gcc targets Linux
# userspace and quietly assumes a libc, a red zone and a dynamic loader we do
# not have. Until `make toolchain` has run we fall back to `gcc -m32` with
# -ffreestanding so Phase 1 can boot on day one.
# ---------------------------------------------------------------------------
CROSS       := i686-elf
CROSS_CC    := $(shell command -v $(CROSS)-gcc 2>/dev/null)

ifneq ($(CROSS_CC),)
  CC      := $(CROSS)-gcc
  LD      := $(CROSS)-gcc
  OBJCOPY := $(CROSS)-objcopy
  TOOLCHAIN_KIND := cross ($(CROSS))
else
  CC      := gcc
  LD      := gcc
  OBJCOPY := objcopy
  ARCHFLAGS := -m32
  TOOLCHAIN_KIND := host gcc -m32 (fallback - run 'make toolchain')
endif

AS := nasm

# ---------------------------------------------------------------------------
# Flags
# ---------------------------------------------------------------------------
BUILD    := build
ISO_DIR  := $(BUILD)/isodir
KERNEL   := $(BUILD)/dibos.elf
ISO      := $(BUILD)/dibos.iso

CFLAGS := $(ARCHFLAGS) -std=gnu11 -ffreestanding -nostdlib -fno-builtin \
          -fno-stack-protector -fno-pic -fno-pie -mno-red-zone \
          -mno-mmx -mno-sse -mno-sse2 \
          -Wall -Wextra -Werror -Wno-unused-parameter \
          -Iinclude -O2 -g

LDFLAGS := $(ARCHFLAGS) -ffreestanding -nostdlib -no-pie -T boot/linker.ld -Wl,--build-id=none
LDLIBS  := -lgcc

ASFLAGS := -f elf32 -g -F dwarf

C_SRCS := $(wildcard kernel/*.c)
S_SRCS := $(wildcard boot/*.asm)
OBJS   := $(patsubst %.c,$(BUILD)/%.o,$(C_SRCS)) $(patsubst %.asm,$(BUILD)/%.o,$(S_SRCS))

QEMU        := qemu-system-i386
QEMU_COMMON := -cdrom $(ISO) -m 128M -no-reboot -no-shutdown -display none

.PHONY: all run debug gdb test iso toolchain clean info

all: iso

info:
	@echo "toolchain : $(TOOLCHAIN_KIND)"
	@echo "CC        : $(CC)"
	@echo "sources   : $(C_SRCS) $(S_SRCS)"

# ---------------------------------------------------------------------------
# Compile
# ---------------------------------------------------------------------------
$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/%.o: %.asm
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(KERNEL): $(OBJS) boot/linker.ld
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)
	@echo "--- multiboot2 header check ---"
	@grub-file --is-x86-multiboot2 $@ && echo "OK: $@ is a valid Multiboot2 image"

# ---------------------------------------------------------------------------
# Bootable ISO via GRUB2
# ---------------------------------------------------------------------------
iso: $(ISO)

$(ISO): $(KERNEL) grub/grub.cfg
	@rm -rf $(ISO_DIR)
	@mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/dibos.elf
	cp grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(ISO_DIR) 2>/dev/null
	@echo "built $@"

# ---------------------------------------------------------------------------
# Run / debug
# ---------------------------------------------------------------------------
run: $(ISO)
	$(QEMU) $(QEMU_COMMON) -serial mon:stdio

debug: $(ISO)
	@echo "QEMU halted at reset. In another terminal: make gdb"
	$(QEMU) $(QEMU_COMMON) -serial mon:stdio -s -S

gdb:
	gdb -q $(KERNEL) \
	    -ex "target remote :1234" \
	    -ex "break kmain" \
	    -ex "continue"

test: $(ISO)
	@bash scripts/test-boot.sh

# ---------------------------------------------------------------------------
# Cross-compiler
# ---------------------------------------------------------------------------
toolchain:
	bash scripts/build-toolchain.sh

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)
