#include "engine/me3dapi.h"

// Two of MEVector2's operators. The exe has the only copy of each at the
// start of the level editor's code, right after its guarded initializer, and
// every file calls them there. MEVector2::operator- (0x004231f0) sits
// between them but is still inline in our header, where the matched callers
// use it. names guessed

// FUNCTION: GRACHTEN 0x004231d0
MEVector2 MEVector2::operator+(const MEVector2& p_other) const
{
    return MEVector2(m_x + p_other.m_x, m_y + p_other.m_y);
}

// FUNCTION: GRACHTEN 0x00423210
MEVector2 MEVector2::operator*(float p_scale) const
{
    return MEVector2(m_x * p_scale, m_y * p_scale);
}
