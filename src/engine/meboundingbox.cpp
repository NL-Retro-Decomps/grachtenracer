#include "engine/mecontrol.h"

// The bounding-box functions (0x004807a0 up to 0x00481000). The file name is
// a guess. Only the two that other matched code calls are placed so far.

// STUB: GRACHTEN 0x004808c0
MEBoundingBox::MEBoundingBox(float p_minX, float p_maxX, float p_minY, float p_maxY, float p_minZ, float p_maxZ)
{
    // TODO: also works out the bounding sphere, or a zero sphere when the box
    // is empty
    m_minX = p_minX;
    m_maxX = p_maxX;
    m_minY = p_minY;
    m_maxY = p_maxY;
    m_minZ = p_minZ;
    m_maxZ = p_maxZ;
}

// STUB: GRACHTEN 0x00480c20
void MEBoundingBox::FUN_00480c20(MEBoundingBox* p_out, const MEVector3& p_offset) const
{
    // TODO: p_out is this box moved by p_offset, sphere included
}
