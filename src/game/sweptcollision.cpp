/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// File name guessed: free float-geometry helpers found between 0x46be40 and
// 0x46c0d0; no class or RTTI hint for this area yet.
#include <math.h>
#include "engine/mevector3.h"

// Tests when the moving point p0->p1 comes within distance p_r0 + p_r1 of the
// moving point c->e. Writes the two time parameters, entry first.
// Name guessed.
// FUNCTION: GRACHTEN 0x0046bf50
char IntersectSweptCircles(
    const MEVector3* p_p0, const MEVector3* p_p1, float p_r0,
    const MEVector3* p_c, const MEVector3* p_e, float p_r1,
    float* p_enter, float* p_leave)
{
    float dx = p_p0->m_x - p_c->m_x;
    float dy = p_p0->m_y - p_c->m_y;
    float dz = p_p0->m_z - p_c->m_z;
    float r = p_r0 + p_r1;

    float dist2 = (dz * dz + dx * dx) + dy * dy;
    float rad2 = r * r;
    if (dist2 <= rad2)
    {
        *p_enter = 0.0f;
        *p_leave = 0.0f;
        return 1;
    }

    MEVector3 v = *p_p1 - *p_p0;
    MEVector3 w = v - *p_e;
    MEVector3 m = w + *p_c;

    float speed2 = (m.m_y * m.m_y + m.m_z * m.m_z) + m.m_x * m.m_x;
    float dot = (m.m_z * dz + m.m_y * dy) + m.m_x * dx;
    float b = dot + dot;
    float disc = b * b - ((dist2 - rad2) * speed2) * 4.0f;
    if (disc >= 0.0f)
    {
        float root = sqrt(disc);
        float half = 0.5f / speed2;
        *p_enter = (root - b) * half;
        *p_leave = (-b - root) * half;
        if (*p_leave < *p_enter)
        {
            float tmp = *p_enter;
            *p_enter = *p_leave;
            *p_leave = tmp;
        }
        return 1;
    }
    return 0;
}
