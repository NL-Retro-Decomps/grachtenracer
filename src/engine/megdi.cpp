#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x004a4d10
CString MEGDI::GetName()
{
    return "GDI";
}

// FUNCTION: GRACHTEN 0x004a4d40
HDC MEGDI::GetDC()
{
    return m_dc;
}
