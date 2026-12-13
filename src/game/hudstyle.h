#ifndef HUDSTYLE_H
#define HUDSTYLE_H

#include "engine/me3dapi.h"

// Two floats the menus and game modules pass to the text controls as a text
// size. Each file that draws text has its own static copies of the size and
// colour constants, so they come from a header like this one. name guessed
struct MESize2 { // SIZE 0x08, name guessed
    // The map's vector of corners starts with four of these. The level editor
    // keeps an out-of-line copy (see the end of game/leveleditor.cpp).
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
    MESize2 operator-() const { return MESize2(-m_x, -m_y); } // name guessed
    MESize2 operator*(float p_scale) const { return MESize2(m_x * p_scale, m_y * p_scale); }
    MESize2 operator/(float p_divisor) const { return *this * (1.0f / p_divisor); } // name guessed

    float m_x; // 0x00
    float m_y; // 0x04
};

#endif // HUDSTYLE_H
