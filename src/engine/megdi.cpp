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

// STUB: GRACHTEN 0x004a4d70
MEGDI::~MEGDI()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004a5180
void MEGDI::VTable0x40()
{
    m_unk0x04 = BitBlt(
                    m_unk0x398 ? m_unk0x398 : m_hdc,
                    m_viewport.left,
                    m_viewport.top,
                    m_viewport.right - m_viewport.left,
                    m_viewport.bottom - m_viewport.top,
                    m_dc,
                    m_viewport.left,
                    m_viewport.top,
                    SRCCOPY
                ) != FALSE;
}
