/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef HUDSTYLE_H
#define HUDSTYLE_H

#include "engine/me3dapi.h"

// Two floats the menus and game modules pass to the text controls as a text
// size. Each file that draws text has its own static copies of the size and
// colour constants, so they come from a header like this one. name guessed
struct MESize2 { // SIZE 0x08, name guessed
    // The map's vector of corners starts with four of these. The level editor
    // calls this constructor out of line when moving a waypoint.
    // name guessed
    // FUNCTION: GRACHTEN 0x0042c740
    // ??0MESize2@@QAE@XZ
    MESize2()
    {
        m_x = 0.0f;
        m_y = 0.0f;
    }
    MESize2(float p_x, float p_y)
    {
        m_x = p_x;
        m_y = p_y;
    }

    MESize2 operator+(const MESize2& p_other) const { return MESize2(m_x + p_other.m_x, m_y + p_other.m_y); }
    MESize2 operator-(const MESize2& p_other) const { return MESize2(m_x - p_other.m_x, m_y - p_other.m_y); } // name guessed
    MESize2 operator-() const; // 0x004490b0, name guessed, defined in ingameinfocontrol.cpp
    // FUNCTION: GRACHTEN 0x004490d0
    float Dot(const MESize2& p_other) const { return p_other.m_y * m_y + p_other.m_x * m_x; } // name guessed

    // The size turned a quarter: (-y, x). name guessed
    // FUNCTION: GRACHTEN 0x004490f0
    MESize2 Perpendicular() const { return MESize2(-m_y, m_x); }

    MESize2 operator*(float p_scale) const { return MESize2(m_x * p_scale, m_y * p_scale); }
    MESize2 operator/(float p_divisor) const { return *this * (1.0f / p_divisor); } // name guessed

    float m_x; // 0x00
    float m_y; // 0x04
};

// The text box returns its measurements as screen coordinates. name guessed
inline MEVector2::MEVector2(const MESize2& p_size) : m_x(p_size.m_x), m_y(p_size.m_y) {}

#endif // HUDSTYLE_H
