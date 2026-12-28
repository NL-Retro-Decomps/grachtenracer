# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Build environment for grachten-racer-re.
# Contains only free software. The VC6 toolchain and the original exe are NOT included:
# mount them at run time (see docker/run.sh).
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN dpkg --add-architecture i386 \
 && apt-get update \
 && apt-get install -y --no-install-recommends \
        wine wine32:i386 python3 python3-venv git ca-certificates \
 && rm -rf /var/lib/apt/lists/*

COPY requirements.txt /tmp/requirements.txt
RUN python3 -m venv /opt/venv \
 && /opt/venv/bin/pip install --no-cache-dir -r /tmp/requirements.txt

# Create the 32-bit Wine prefix once, so builds don't pay for it.
ENV WINEARCH=win32 WINEPREFIX=/opt/wineprefix WINEDEBUG=-all
RUN wineboot --init && wineserver --wait && chmod -R a+rX /opt/wineprefix

ENV MSVC6_ROOT=/toolchain/vs6sp4 RECCMP_VENV=/opt/venv PYTHON=/opt/venv/bin/python
WORKDIR /work
ENTRYPOINT ["/work/docker/entrypoint.sh"]
CMD ["tools/check.sh"]
