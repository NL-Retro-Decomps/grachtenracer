#include <afxwin.h>

#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

// GLOBAL: GRACHTEN 0x00523f00
POINT g_linePoints[2]; // name guessed: DrawLine's two ends

// GLOBAL: GRACHTEN 0x00523f10
POINT g_polygonPoints[16]; // name guessed: DrawPolygon's corners; the 16 is a guess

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

// FUNCTION: GRACHTEN 0x004a4d70
MEGDI::~MEGDI()
{
    FUN_00478f60();
    if (m_oldBitmap) {
        SelectObject(m_dc, m_oldBitmap);
    }
    DeleteObject(m_bitmap);
    DeleteDC(m_dc);
}

// FUNCTION: GRACHTEN 0x004a4e00
void MEGDI::DrawPolygon(MEPolygon* p_polygon)
{
    const MEColor& color = p_polygon->m_vertices[0].m_color;
    CPen pen(PS_SOLID, 1, RGB(color.m_red, color.m_green, color.m_blue));
    HGDIOBJ oldPen = SelectObject(m_dc, pen);
    CBrush brush(RGB(color.m_red, color.m_green, color.m_blue));
    HGDIOBJ oldBrush = SelectObject(m_dc, brush);
    for (int i = 0; i < p_polygon->m_count; i++) {
        g_polygonPoints[i].x = p_polygon->m_vertices[i].m_position.m_x;
        g_polygonPoints[i].y = p_polygon->m_vertices[i].m_position.m_y;
    }
    Polygon(m_dc, g_polygonPoints, p_polygon->m_count);
    SelectObject(m_dc, oldBrush);
    SelectObject(m_dc, oldPen);
}


// FUNCTION: GRACHTEN 0x004a4f60
void MEGDI::DrawLine(MEVertex* p_vertices)
{
    const MEColor& color = p_vertices[0].m_color;
    CPen pen(PS_SOLID, 1, RGB(color.m_red, color.m_green, color.m_blue));
    HGDIOBJ oldPen = SelectObject(m_dc, pen);
    for (int i = 0; i < 2; i++) {
        g_linePoints[i].x = p_vertices[i].m_position.m_x;
        g_linePoints[i].y = p_vertices[i].m_position.m_y;
    }
    Polygon(m_dc, g_linePoints, 2);
    SelectObject(m_dc, oldPen);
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

// Empty in the exe.
void MEGDI::VTable0x28()
{
}

void MEGDI::VTable0x74(bool p_a, bool p_b)
{
}

void MEGDI::VTable0x78(int p_mode)
{
}

void MEGDI::SetTexture(METexture* p_texture)
{
}
// No alpha test, cull mode or fog in software: empty in the exe too.
void MEGDI::VTable0x7c(bool p_on, float p_ref)
{
}

void MEGDI::VTable0x80(int p_mode)
{
}

void MEGDI::VTable0x88(const MEWorldUnk0xb0& p_fog)
{
}
