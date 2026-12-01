#include <afxwin.h>

#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x004a4ad0
MEGDI::MEGDI(HWND p_hwnd) : ME3DSWAPI(p_hwnd, 0, 0, 1, false), m_dc(NULL), m_bitmap(NULL), m_oldBitmap(NULL)
{
    m_dc = CreateCompatibleDC(m_unk0x398 ? m_unk0x398 : m_hdc);
    FUN_00478f30();
}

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

// FUNCTION: GRACHTEN 0x004a5040
void MEGDI::VTable0x20(const MEColor& p_color)
{
    CBrush brush(RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    RECT rect;
    rect.left = 0;
    rect.top = 0;
    rect.right = m_width;
    rect.bottom = m_height;
    FillRect(m_dc, &rect, brush);
}

// FUNCTION: GRACHTEN 0x004a50f0
void MEGDI::VTable0x24(const MEColor& p_color)
{
    CBrush brush(RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    FillRect(m_dc, &m_viewport, brush);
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

// FUNCTION: GRACHTEN 0x004a51d0
void MEGDI::VTable0x5c()
{
    ME3DAPI::VTable0x5c();
    if (m_oldBitmap) {
        SelectObject(m_dc, m_oldBitmap);
    }
    if (m_bitmap) {
        DeleteObject(m_bitmap);
    }
    m_bitmap = CreateCompatibleBitmap(m_unk0x398 ? m_unk0x398 : m_hdc, m_width, m_height);
    m_oldBitmap = SelectObject(m_dc, m_bitmap);
}
