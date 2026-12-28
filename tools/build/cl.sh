#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Run the VC6 SP4 compiler under Wine. Usage: tools/build/cl.sh [cl args...]
exec "$(dirname "${BASH_SOURCE[0]}")/msvc.sh" CL "$@"
