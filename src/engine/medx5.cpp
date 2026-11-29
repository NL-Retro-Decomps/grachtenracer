#include "engine/medx5.h"

// FUNCTION: GRACHTEN 0x004a6b90
void MEDX5::ReleaseDC(HDC p_dc)
{
    m_surface->ReleaseDC(p_dc);
}
