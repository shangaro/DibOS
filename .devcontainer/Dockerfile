FROM mcr.microsoft.com/devcontainers/base:ubuntu-24.04

ENV DEBIAN_FRONTEND=noninteractive

# Toolchain, emulator, ISO tooling, and cross-compiler build prerequisites.
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        gcc-multilib \
        g++-multilib \
        nasm \
        make \
        bison \
        flex \
        texinfo \
        libgmp-dev \
        libmpc-dev \
        libmpfr-dev \
        libisl-dev \
        qemu-system-x86 \
        gdb \
        xorriso \
        mtools \
        grub-common \
        grub2-common \
        grub-pc-bin \
        python3 \
        python3-pip \
        curl \
        wget \
        file \
        bsdmainutils \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

# Cross-compiler install prefix. Persisted in the image layer, not the workspace,
# so a rebuilt Codespace does not re-download it into git.
ENV DIBOS_PREFIX=/opt/cross
ENV PATH="${DIBOS_PREFIX}/bin:${PATH}"
RUN mkdir -p ${DIBOS_PREFIX} && chown vscode:vscode ${DIBOS_PREFIX}

USER vscode
