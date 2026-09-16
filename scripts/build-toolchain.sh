#!/usr/bin/env bash
# Build an i686-elf cross-compiler into $DIBOS_PREFIX (default /opt/cross).
#
# Why this matters: the host gcc targets Linux userspace. It may emit code that
# assumes a libc, a dynamic loader, a red zone, or SSE registers the kernel has
# not enabled. A cross-compiler targeting bare i686-elf makes those assumptions
# structurally impossible instead of merely unlikely.
#
# One-time cost: roughly 30-45 minutes on a 4-core Codespace.
set -euo pipefail

PREFIX="${DIBOS_PREFIX:-/opt/cross}"
TARGET=i686-elf
BINUTILS_VER="${BINUTILS_VER:-2.42}"
GCC_VER="${GCC_VER:-13.2.0}"
JOBS="$(nproc)"
SRC="${DIBOS_TOOLCHAIN_SRC:-/tmp/dibos-toolchain}"

export PATH="$PREFIX/bin:$PATH"

if command -v "$TARGET-gcc" >/dev/null 2>&1; then
    echo "==> $TARGET-gcc already present: $(command -v $TARGET-gcc)"
    "$TARGET-gcc" --version | head -1
    exit 0
fi

mkdir -p "$SRC" "$PREFIX"
cd "$SRC"

echo "==> fetching sources"
[[ -f binutils-$BINUTILS_VER.tar.xz ]] || \
    curl -fLO "https://ftp.gnu.org/gnu/binutils/binutils-$BINUTILS_VER.tar.xz"
[[ -f gcc-$GCC_VER.tar.xz ]] || \
    curl -fLO "https://ftp.gnu.org/gnu/gcc/gcc-$GCC_VER/gcc-$GCC_VER.tar.xz"

[[ -d binutils-$BINUTILS_VER ]] || tar xf binutils-$BINUTILS_VER.tar.xz
[[ -d gcc-$GCC_VER ]]           || tar xf gcc-$GCC_VER.tar.xz

echo "==> building binutils $BINUTILS_VER"
rm -rf build-binutils && mkdir build-binutils && cd build-binutils
../binutils-$BINUTILS_VER/configure \
    --target="$TARGET" \
    --prefix="$PREFIX" \
    --with-sysroot \
    --disable-nls \
    --disable-werror
make -j"$JOBS"
make install
cd "$SRC"

echo "==> building gcc $GCC_VER (C only, no libc)"
rm -rf build-gcc && mkdir build-gcc && cd build-gcc
../gcc-$GCC_VER/configure \
    --target="$TARGET" \
    --prefix="$PREFIX" \
    --disable-nls \
    --enable-languages=c \
    --without-headers
make -j"$JOBS" all-gcc
make -j"$JOBS" all-target-libgcc
make install-gcc
make install-target-libgcc
cd "$SRC"

echo "==> done"
"$TARGET-gcc" --version | head -1
echo "Add to PATH if needed: export PATH=\"$PREFIX/bin:\$PATH\""
