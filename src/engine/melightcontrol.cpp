#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00415a50
MEVector3 MELightControl::VTable0x44()
{
    return MEVector3(m_matrix[3], m_matrix[7], m_matrix[11]);
}
