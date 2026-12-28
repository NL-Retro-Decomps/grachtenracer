/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"

// The port's version of src/engine/mecpu.cpp. The game looks at the processor to
// choose how much it draws at first. Any computer the port runs on is far faster
// than the fastest the original knew, so that is what it gets to hear.

int MEGetCPUInfo(int)
{
    return 6;
}

unsigned int MEGetCPUSpeed()
{
    return 1000;
}

void MEDebugCPUInfo()
{
}
