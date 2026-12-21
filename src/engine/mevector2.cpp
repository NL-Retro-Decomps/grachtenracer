#include "engine/me3dapi.h"

// The exe keeps these three operations at the start of the level editor's
// code, right after its guarded initializer. names guessed

// FUNCTION: GRACHTEN 0x004231d0
MEVector2 MEVector2::operator+(const MEVector2& p_other) const
{
    return MEVector2(m_x + p_other.m_x, m_y + p_other.m_y);
}

// CWaterArea calls this subtraction out of line. The inline operator in
// me3dapi.h fills a local result in x, y order instead. name guessed
// FUNCTION: GRACHTEN 0x004231f0
MEVector2 MEVector2::Difference(const MEVector2& p_other) const
{
    return MEVector2(m_x - p_other.m_x, m_y - p_other.m_y);
}

// FUNCTION: GRACHTEN 0x00423210
MEVector2 MEVector2::operator*(float p_scale) const
{
    return MEVector2(m_x * p_scale, m_y * p_scale);
}

// Near the end of the level editor's code like LengthSquared; 17 callers.
// FUNCTION: GRACHTEN 0x0042c750
MEVector2 MEVector2::operator/(float p_divisor) const
{
    float scale = 1.0f / p_divisor;
    return MEVector2(m_x * scale, m_y * scale);
}

// The exe's only copy sits near the end of the level editor's code; 42
// callers. name guessed
// FUNCTION: GRACHTEN 0x0042c770
float MEVector2::LengthSquared() const
{
    return m_x * m_x + m_y * m_y;
}

// The unit vector of this one: each component times 1 / Length(). Far from
// the other operators; the power-up behaviour and the object list call it.
// name guessed
// FUNCTION: GRACHTEN 0x0045d480
MEVector2 MEVector2::Normalized() const // name guessed
{
    float fLen = sqrt(m_x * m_x + m_y * m_y);
    float fScale = 1.0f / fLen;
    return MEVector2(m_x * fScale, m_y * fScale);
}
