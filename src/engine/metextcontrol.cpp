#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(METextControl, 0x10c)

// The distance the text sits from the camera. What it means is not known.
// GLOBAL: GRACHTEN 0x004ed4a0
static const float g_unk0x4ed4a0 = -10999.0f; // name guessed

// FUNCTION: GRACHTEN 0x0044fe90
float METextControl::VTable0x1c()
{
    return g_unk0x4ed4a0;
}
// The width one character of the face takes; the text control adds these up
// when it lays its text out. names guessed
// FUNCTION: GRACHTEN 0x0048bc20
int MEFont::GetCharWidth(unsigned char p_char) // name guessed
{
    if (p_char == ' ') {
        p_char = 'x';
    }
    else if (p_char == '\n') {
        return 0;
    }
    return m_widths[p_char];
}

// Nothing decompiled measures text yet; this keeps the out-of-line copy the
// original obj had (docs/COMPILER.md). Delete it once the function at
// 0x0048bc50 or FUN_0048c510 is decompiled.
static int (MEFont::*const g_fontCharWidth)(unsigned char) =
    &MEFont::GetCharWidth;

// STUB: GRACHTEN 0x0048c130
METextControl::METextControl(
    float p_unk0,
    float p_unk1,
    float p_unk2,
    float p_unk3,
    float p_unk4,
    CString p_text,
    MEColor p_unk6,
    const char* p_font, // name guessed: the font's bitmap
    bool p_unk8,
    bool p_unk9,
    undefined4 p_unk10
)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0048c3f0
CString METextControl::GetName()
{
    return "TextControl";
}

// FUNCTION: GRACHTEN 0x0048c440
METextControl::~METextControl()
{
}

// FUNCTION: GRACHTEN 0x0048c4b0
void METextControl::VTable0x0c()
{
    if (m_unk0x101) {
        FUN_0048c510();
    }
    if (m_unk0x100) {
        g_unk0x522e6c->FUN_00478ce0(1, 1);
        g_unk0x522e6c->VTable0x18(m_matrix);
        g_unk0x522e6c->FUN_0047a410(&m_face);
        g_unk0x522e6c->FUN_00478ce0(0, 1);
    }
}

// STUB: GRACHTEN 0x0048c510
void METextControl::FUN_0048c510()
{
    // TODO
}


