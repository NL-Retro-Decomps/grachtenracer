#!/usr/bin/env bash
# Run the VC6 SP4 compiler under Wine. Usage: tools/build/cl.sh [cl args...]
exec "$(dirname "${BASH_SOURCE[0]}")/msvc.sh" CL "$@"
