/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "widescreen.h"

#include <math.h>

static float g_sideSpace;

float PortSideSpace()
{
    return g_sideSpace;
}

void PortSetSideSpace(float p_space)
{
    g_sideSpace = p_space;
}

float PortWideAngle(float p_fov)
{
    return 2.0f * atan(tan(p_fov * 0.5f) * (1.0f + 2.0f * g_sideSpace));
}
