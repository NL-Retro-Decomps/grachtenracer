# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# The compilers for the downloads. Ubuntu 22.04, so that the Linux program also starts on
# systems of that age: it needs at least the C library it was built with.
FROM ubuntu:22.04
RUN dpkg --add-architecture i386 && apt-get update && apt-get install -y --no-install-recommends \
        ca-certificates g++-multilib make pkg-config python3-pip zip \
        g++-mingw-w64-i686-posix \
        libx11-dev:i386 libxext-dev:i386 libxcursor-dev:i386 libxi-dev:i386 libxfixes-dev:i386 \
        libxrandr-dev:i386 libxss-dev:i386 \
        libpulse-dev:i386 libasound2-dev:i386 libudev-dev:i386 libdbus-1-dev:i386 \
    && rm -rf /var/lib/apt/lists/*
# Ubuntu's own is too old.
RUN pip install --no-cache-dir cmake==3.31.6
