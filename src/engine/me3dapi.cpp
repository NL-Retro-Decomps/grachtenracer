#include "engine/me3dapi.h"
#include "engine/meutil.h"

// The colour slot 0x1c clears the screen to. name guessed
// GLOBAL: GRACHTEN 0x00523318
MEColor g_unk0x523318;

// FUNCTION: GRACHTEN 0x00478910
void ME3DAPI::VTable0x18(const METransform& p_transform)
{
    m_unk0x330 = p_transform;
    m_unk0x360 = p_transform;
    m_unk0x360.FUN_0046a9b0();
}

// FUNCTION: GRACHTEN 0x00478950
void ME3DAPI::VTable0x2c(HDC p_dc)
{
    m_unk0x398 = p_dc;
}

// STUB: GRACHTEN 0x00478980
ME3DAPI::~ME3DAPI()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00478b30
void ME3DAPI::VTable0x5c()
{
    if (m_unk0x18) {
        RECT rect;
        GetClientRect(m_hwnd, &rect);
        m_width = rect.right - rect.left;
        m_height = rect.bottom - rect.top;
    }
}

// FUNCTION: GRACHTEN 0x00478cb0
void ME3DAPI::VTable0x1c()
{
    for (int i = 0; i < 2; i++) {
        VTable0x38();
        VTable0x20(g_unk0x523318);
        VTable0x3c();
        VTable0x40();
    }
}

// STUB: GRACHTEN 0x00478ce0
void ME3DAPI::FUN_00478ce0(int p_a, int p_b)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00478f30
void ME3DAPI::FUN_00478f30()
{
    VTable0x08(0);
    VTable0x5c();
    VTable0x1c();
    FUN_00477510();
    FUN_004968b0();
}

// STUB: GRACHTEN 0x00478f60
void ME3DAPI::FUN_00478f60()
{
    // TODO
}

// STUB: GRACHTEN 0x00479240
void ME3DAPI::VTable0x0c(undefined4 p_a, undefined4 p_b, undefined4 p_c)
{
    // TODO
}

// STUB: GRACHTEN 0x004793f0
void ME3DAPI::VTable0x10(undefined4 p_a, undefined4 p_b, undefined4 p_c)
{
    // TODO
}

// STUB: GRACHTEN 0x00479850
void ME3DAPI::FUN_00479850()
{
    // TODO
}

// STUB: GRACHTEN 0x00479870
void ME3DAPI::FUN_00479870()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00479d40
bool ME3DAPI::VTable0x38()
{
    return true;
}

// STUB: GRACHTEN 0x00479d50
bool ME3DAPI::VTable0x3c()
{
    // TODO
    return true;
}

// FUNCTION: GRACHTEN 0x0047a070
void ME3DAPI::SetPixel(const MEVector2& p_pos, const MEColor& p_color)
{
    HDC dc = GetDC();
    ::SetPixel(dc, (int) p_pos.m_x, (int) p_pos.m_y, RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    ReleaseDC(dc);
}

// FUNCTION: GRACHTEN 0x0047a0c0
MEColor ME3DAPI::GetPixel(int p_x, int p_y)
{
    COLORREF color = ::GetPixel(m_hdc, p_x, p_y);
    return MEColor(GetRValue(color), GetGValue(color), GetBValue(color));
}

// FUNCTION: GRACHTEN 0x0047a100
void ME3DAPI::DrawString(const MEVector2& p_pos, const char* p_text, const MEColor& p_color)
{
    HDC dc = GetDC();
    SetTextColor(dc, RGB(p_color.m_red, p_color.m_green, p_color.m_blue));
    SetBkMode(dc, TRANSPARENT);
    TextOut(dc, (int) p_pos.m_x, (int) p_pos.m_y, p_text, strlen(p_text));
    ReleaseDC(dc);
}

// STUB: GRACHTEN 0x0047a410
void ME3DAPI::FUN_0047a410(void* p_unk)
{
    // TODO
}
