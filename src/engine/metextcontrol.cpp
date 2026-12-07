#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/meimage.h"

DECOMP_SIZE_ASSERT(METextControl, 0x10c)

// The distance the text sits from the camera. What it means is not known.
// GLOBAL: GRACHTEN 0x004ed4a0
static const float g_unk0x4ed4a0 = -10999.0f; // name guessed

// FUNCTION: GRACHTEN 0x0044fe90
float METextControl::VTable0x1c()
{
    return g_unk0x4ed4a0;
}

// Fonts are kept by their bitmap's name, in capitals and with backslashes;
// the first request loads one. name guessed
// FUNCTION: GRACHTEN 0x0048b800
MEFont* MEGetFont(const char* p_name) // name guessed
{
    // GLOBAL: GRACHTEN 0x00523660
    static std::map<CString, MEFont> s_fonts; // name guessed
    CString name(p_name);                     // name guessed
    name.MakeUpper();
    name.Replace('/', '\\');
    std::map<CString, MEFont>::iterator it = s_fonts.find(name);
    if (it != s_fonts.end()) {
        return &(*it).second;
    }
    {
        MEFont font(p_name); // name guessed
        s_fonts[name] = font;
    }
    MEFont* result = &(*s_fonts.find(name)).second; // name guessed
    result->Load();
    return result;
}

// FUNCTION: GRACHTEN 0x0048bba0
MEFont::~MEFont()
{
    delete m_image;
    m_image = NULL;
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

// Loads the font's bitmap, a grid of 16 by 16 characters, and measures each
// character: its width is the rightmost column of its cell that has an
// opaque pixel. A space and a newline measure from the first cell.
// 49.35%: the original keeps the counter in ebx and the cell's height on the
// stack, and stores the two scales through stack temporaries; an MEVector2
// for them matched those stores but cost MEGetFont its inlined pair
// destructor.
// FUNCTION: GRACHTEN 0x0048bfe0
void MEFont::Load()
{
    if (m_image == NULL) {
        m_image = MEGetImage(m_unk0x00.c_str(), true);
    }
    m_unk0x14 = 1.0f / m_image->m_width;
    m_unk0x18 = 1.0f / m_image->m_height;
    memset(m_unk0x11c, 0xff, sizeof(m_unk0x11c));
    for (int c = 0; c < 256; c++) {
        int cellWidth = m_image->m_width / 16;   // name guessed
        int cellHeight = m_image->m_height / 16; // name guessed
        int left;                                // name guessed
        int top;                                 // name guessed
        if ((unsigned char) c == ' ' || (unsigned char) c == '\n') {
            left = 0;
            top = 0;
        }
        else {
            left = (unsigned char) c % 16 * cellWidth;
            top = (unsigned char) c / 16 * cellHeight;
        }
        m_widths[c] = 0;
        for (int y = 0; y < cellHeight; y++) {
            for (int x = cellWidth - 1; x >= 0; x--) {
                MEColor pixel = m_image->m_pixels[(top + y) * m_image->m_width + x + left]; // name guessed
                if (pixel.m_alpha > 127) {
                    if (x > m_widths[c]) {
                        m_widths[c] = x;
                    }
                    break;
                }
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x0048c130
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
) :
    m_unk0xa0(p_unk8), m_unk0xa1(p_unk9), m_font(NULL), m_text(p_text), m_unk0xac(p_unk0), m_unk0xb0(p_unk1),
    m_unk0xb4(p_unk2), m_unk0xb8(p_unk3), m_unk0xbc(p_unk6), m_unk0xc0(p_unk6), m_unk0xc4(p_unk4),
    m_unk0xc8(p_unk3 * 0.2f), m_unk0xcc(p_unk10), m_unk0x104(0.0f), m_unk0x108(0)
{
    if (m_unk0xb8 == 0.0f) {
        m_unk0xb8 = (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left) * m_unk0xb4 /
                    (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top);
    }
    m_font = MEGetFont(p_font);

    CString alpha = p_font; // name guessed
    alpha.MakeUpper();
    alpha.Replace(".BMP", "_ALPHA.BMP");
    MEMaterial material; // name guessed
    material.SetColor(m_unk0xbc);
    material.m_unk0x20 = p_font;
    material.m_unk0x24 = alpha;
    material.m_unk0x28 = 7;
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x30 = false;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    m_face.m_unk0x04 = (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(material);
    m_unk0x100 = false;
    FUN_0048c510();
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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0048c510
void METextControl::FUN_0048c510()
{
    // TODO
}
#pragma auto_inline(on)



// Takes the new text and marks the control for a rebuild, unless the text
// stays the same.
// FUNCTION: GRACHTEN 0x0048cf70
void METextControl::SetText(CString p_text)
{
    if (m_text != p_text) {
        m_text = p_text;
        m_unk0x101 = true;
    }
}
