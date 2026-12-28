/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "library/newxstringcopy.h"
#include "library/newxstringerase.h"
#include "engine/mecontrol.h"
#include "engine/mefont.h"
#include "engine/mematerial.h"
#include "engine/meimage.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "engine/methreedwords.h"
#include "engine/metwodwords.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <map>

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. MEGetFont's map of fonts
// builds its tree with it (0x0048d760).
template<>
inline void _Tree<CString, pair<const CString, MEFont>, map<CString, MEFont, less<CString>, allocator<MEFont> >::_Kfn,
    less<CString>, allocator<MEFont> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

DECOMP_SIZE_ASSERT(METextControl, 0x10c)

// The distance the text sits from the camera. What it means is not known.
// GLOBAL: GRACHTEN 0x004ed4a0
static const float g_textDrawDepth = -10999.0f; // name guessed

// FUNCTION: GRACHTEN 0x0044fe90
float METextControl::GetDrawDepth()
{
    return g_textDrawDepth;
}

// Fonts are kept by their bitmap's name, in capitals and with backslashes;
// the first request loads one. name guessed
// MEGetFont's font map and the guard byte of its first-use construction,
// by their mangled names: reccmp pairs a function's static only by name.
// GLOBAL: GRACHTEN 0x00523660
// ?s_fonts@?1??MEGetFont@@YAPAUMEFont@@PBD@Z@4V?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@std@@A

// GLOBAL: GRACHTEN 0x00523674
// ??_B?1??MEGetFont@@YAPAUMEFont@@PBD@Z@51

// Whether p_it is a font in p_fonts. name guessed
inline bool IsFont(std::map<CString, MEFont>::iterator p_it, std::map<CString, MEFont>& p_fonts)
{
    return p_it != p_fonts.end();
}

// FUNCTION: GRACHTEN 0x0048b800
inline MEFont* MEGetFont(const char* p_name) // name guessed
{
    static std::map<CString, MEFont> s_fonts; // name guessed
    CString name(p_name);                     // name guessed
    name.MakeUpper();
    name.Replace('/', '\\');
    std::map<CString, MEFont>::iterator it = s_fonts.find(name);
    if (IsFont(it, s_fonts)) {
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
        return GetCharWidth('x');
    }
    if (p_char == '\n') {
        return 0;
    }
    return m_widths[p_char];
}

// Whether a pixel of the font's bitmap counts as part of the character.
// name guessed
inline bool IsOpaque(const MEColor& p_pixel)
{
    return p_pixel.m_alpha > 127;
}

// The size of one cell of the font's bitmap. name guessed
struct MEFontCell { // SIZE 0x08
    int m_width;  // 0x00, name guessed
    int m_height; // 0x04, name guessed
};

// name guessed
inline MEFontCell GetCellSize(const MEFont* p_font)
{
    MEFontCell cell;
    cell.m_width = p_font->m_image->GetWidth() / 16;
    cell.m_height = p_font->m_image->GetHeight() / 16;
    return cell;
}

// Where p_char's cell starts in the font's bitmap; a space and a newline use
// the first cell. name guessed
inline void GetCell(const MEFont* p_font, unsigned char p_char, int& p_x, int& p_y)
{
    MEFontCell cell = GetCellSize(p_font);
    if (p_char == ' ' || p_char == '\n') {
        p_x = 0;
        p_y = 0;
    }
    else {
        p_x = p_char % 16 * cell.m_width;
        p_y = p_char / 16 * cell.m_height;
    }
}

// name guessed
inline MEColor GetPixel(const MEImage* p_image, int p_x, int p_y)
{
    return p_image->m_pixels[p_y * p_image->GetWidth() + p_x];
}

// The kerning of a pair: for each row of the two cells, the rightmost opaque
// column of p_first and the leftmost one of p_second; the smallest gap over
// the rows, less the room p_first leaves in its cell, is how far p_second
// moves left. Kept in m_kerning, at most 0xfe. names guessed
// FUNCTION: GRACHTEN 0x0048bc50
int MEFont::MeasureKerning(unsigned char p_first, unsigned char p_second)
{
    bool ok = m_image->m_ok; // name guessed
    if (ok) {
        int cellWidth = m_image->GetWidth() / 16;   // name guessed
        int cellHeight = m_image->GetHeight() / 16; // name guessed
        std::vector<int> right;                     // name guessed: of p_first, per row
        std::vector<int> left;                      // name guessed: of p_second, per row
        int x;                                      // name guessed
        int y;                                      // name guessed
        GetCell(this, p_first, x, y);
        int row; // name guessed
        for (row = 0; row < cellHeight; row++) {
            right.push_back(0);
            for (int column = cellWidth - 1; column >= 0; column--) {
                MEColor pixel = GetPixel(m_image, column + x, y + row); // name guessed
                if (IsOpaque(pixel)) {
                    right[row] = column;
                    break;
                }
            }
        }
        GetCell(this, p_second, x, y);
        for (row = 0; row < cellHeight; row++) {
            left.push_back(cellWidth * 2);
            for (int column = 0; column < cellWidth; column++) {
                MEColor pixel = GetPixel(m_image, column + x, y + row); // name guessed
                if (IsOpaque(pixel)) {
                    left[row] = column + cellWidth;
                    break;
                }
            }
        }

        unsigned char kerning = left[0] - right[0]; // name guessed
        for (row = 1; row < cellHeight; row++) {
            if (left[row] - right[row] < kerning) {
                kerning = left[row] - right[row];
            }
        }
        if (kerning > cellWidth - GetCharWidth(p_first)) {
            kerning += GetCharWidth(p_first) - cellWidth;
        }
        else {
            kerning = 0;
        }
        unsigned char stored = kerning > 0xfe ? 0xfe : kerning; // name guessed
        m_kerning[p_first * 256 + p_second] = stored;
        return kerning;
    }
    return 0;
}

// Loads the font's bitmap, a grid of 16 by 16 characters, and measures each
// character: its width is the rightmost column of its cell that has an
// opaque pixel. A space and a newline measure from the first cell.
// FUNCTION: GRACHTEN 0x0048bfe0
void MEFont::Load()
{
    if (m_image == NULL) {
        m_image = MEGetImage(m_name.c_str(), true);
    }
    MEFontTexel texel; // name guessed
    texel.m_x = 1.0f / m_image->m_width;
    texel.m_y = 1.0f / m_image->m_height;
    m_texel = texel;
    // Not a memset: the loop is what makes VC6 set up the pointer to the width
    // after filling the table.
    for (int i = 0; i < sizeof(m_kerning); i++) {
        m_kerning[i] = 0xff;
    }
    for (int c = 0; c < 256; c++) {
        int cellWidth = m_image->m_width / 16;   // name guessed
        int cellHeight = m_image->m_height / 16; // name guessed
        int x;                                   // name guessed
        int y;                                   // name guessed
        GetCell(this, (unsigned char) c, x, y);
        m_widths[c] = 0;
        for (int row = 0; row < cellHeight; row++) {
            for (int column = cellWidth - 1; column >= 0; column--) {
                MEColor pixel = GetPixel(m_image, column + x, y + row); // name guessed
                if (IsOpaque(pixel)) {
                    if (column > m_widths[c]) {
                        m_widths[c] = column;
                    }
                    break;
                }
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x0048c130
METextControl::METextControl(
    float p_x,
    float p_y,
    float p_charWidth,
    float p_charHeight,
    float p_charSpacing,
    CString p_text,
    MEColor p_color,
    const char* p_font, // name guessed: the font's bitmap
    bool p_proportional,
    bool p_kerning,
    undefined4 p_alignment
) :
    m_proportional(p_proportional), m_kerning(p_kerning), m_font(NULL), m_text(p_text), m_x(p_x), m_y(p_y),
    m_charWidth(p_charWidth), m_charHeight(p_charHeight), m_topColor(p_color), m_bottomColor(p_color), m_charSpacing(p_charSpacing),
    m_lineSpacing(p_charHeight * 0.2f), m_alignment(p_alignment), m_width(0.0f), m_height(0)
{
    if (m_charHeight == 0.0f) {
        m_charHeight = (g_3dAPI->m_viewport.right - g_3dAPI->m_viewport.left) * m_charWidth /
                    (g_3dAPI->m_viewport.bottom - g_3dAPI->m_viewport.top);
    }
    #pragma inline_depth(0)
    m_font = MEGetFont(p_font);
    #pragma inline_depth()

    CString alpha = p_font; // name guessed
    alpha.MakeUpper();
    alpha.Replace(".BMP", "_ALPHA.BMP");
    MEMaterial material; // name guessed
    material.SetColor(m_topColor);
    material.m_textureFilename = p_font;
    material.m_alphaFilename = alpha;
    material.m_textureEffect = 7;
    material.m_depthTest = false;
    material.m_depthWrite = false;
    material.m_mipmaps = false;
    material.m_skipLevels = 0;
    material.m_disableFog = true;
    m_face.m_material = (MERefPtr<MEFaceMaterial>&) (const MERefPtr<MEReferencable>&) MELoadMaterial(material);
    m_hasLayout = false;
    Layout();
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
void METextControl::Draw()
{
    if (m_changed) {
        Layout();
    }
    if (m_hasLayout) {
        g_3dAPI->SetScreenSpace(1, 1);
        g_3dAPI->SetModelTransform(m_matrix);
        g_3dAPI->DrawFaceNow(&m_face);
        g_3dAPI->SetScreenSpace(0, 1);
    }
}

// How far the second character of a pair moves back towards the first: the
// font's m_kerning keeps what MeasureKerning worked out, 0xff while it is not
// known yet. name guessed
inline int GetKerning(MEFont* p_font, unsigned char p_first, unsigned char p_second)
{
    if (p_first == ' ' || p_first == '\n' || p_second == ' ' || p_second == '\n') {
        return 0;
    }
    if (p_font->m_kerning[p_first * 0x100 + p_second] != 0xff) {
        return p_font->m_kerning[p_first * 0x100 + p_second];
    }
    return p_font->MeasureKerning(p_first, p_second);
}

// name guessed
static inline bool IsFontLoaded(const MEFont* p_font)
{
    return p_font->m_image && p_font->m_image->m_ok;
}

// Both corners of a cell in the 16 by 16 font grid, one texel short at
// the far edges. A space and a newline use the first cell. names guessed
static inline void GetCharCoords(const MEFont* p_font, unsigned char p_char, MEVector2& p_uv, MEVector2& p_end)
{
    if (p_char != ' ' && p_char != '\n') {
        p_uv = MEVector2(p_char % 16 * 0.0625f, (p_char >> 4) * 0.0625f);
    }
    else {
        p_uv = MEVector2(0.0f, 0.0f);
    }
    p_end = MEVector2(p_uv.m_x + 0.0625f, p_uv.m_y + 0.0625f).Difference(*(const MEVector2*) &p_font->m_texel);
}

// MEVertex with its texture coordinate copied out of line (0x0043ad50).
// The first three corners also call the zeroing constructor at 0x00404520.
// The fourth inlines it, as in the particle quads. Names guessed.
struct METextVertex { // SIZE 0x24, names guessed
    METextVertex(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_color(p_color),
          m_texCoord((const CTwoDwords&) p_texCoord)
    {
    }

    MEVector3 m_position;  // 0x00
    CThreeDwords m_normal; // 0x0c
    MEColor m_color;       // 0x18
    CTwoDwords m_texCoord; // 0x1c
};

struct METextVertexInlineNormal { // SIZE 0x24, names guessed
    METextVertexInlineNormal(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_normal(0.0f, 0.0f, 0.0f), m_color(p_color),
          m_texCoord((const CTwoDwords&) p_texCoord)
    {
    }

    MEVector3 m_position;  // 0x00
    MEVector3 m_normal;    // 0x0c
    MEColor m_color;       // 0x18
    CTwoDwords m_texCoord; // 0x1c
};

DECOMP_SIZE_ASSERT(METextVertex, 0x24)
DECOMP_SIZE_ASSERT(METextVertexInlineNormal, 0x24)

// The two-argument insert in push_back stays a call (0x004a0da0). names guessed
static inline void AppendLine(std::vector<float>& p_lines, const float& p_value)
{
    std::vector<float>::iterator last = p_lines.end();
#pragma inline_depth(0)
    p_lines.insert(last, p_value);
#pragma inline_depth()
}

// Measures the lines, places them by m_alignment, and fills
// the face's buffers with one quad per character: its corner in the font's
// 16 by 16 grid of characters, m_topColor above and m_bottomColor
// below. names guessed
// FUNCTION: GRACHTEN 0x0048c510
void METextControl::Layout()
{
    int length = m_text.GetLength(); // name guessed
    m_hasLayout = false;
    if (!IsFontLoaded(m_font) || !length) {
        return;
    }
    int count = 0; // name guessed: the characters that are drawn
    int i;
    for (i = 0; i < length; i++) {
        if (m_text[i] != ' ' && m_text[i] != '\n') {
            count++;
        }
    }
    if (!count) {
        return;
    }

    int cellWidth = m_font->m_image->GetWidth() / 16; // name guessed
    int vertexCount = count * 4;                   // name guessed
    int indexCount = count * 6;                    // name guessed
    if (!m_face.m_vertices || m_face.m_vertices->m_count < vertexCount) {
        MEVertexBuffer* vertices = MECreateVertexBuffer(vertexCount, true); // name guessed
        if (m_face.m_vertices.m_ptr != vertices) {
            if (m_face.m_vertices.m_ptr) {
                m_face.m_vertices.m_ptr->ReleaseCount();
                m_face.m_vertices.m_ptr = NULL;
            }
            m_face.m_vertices.m_ptr = vertices;
            ((CRefHolder*) &m_face.m_vertices)->AddRefHolder();
        }
    }
    if (!m_face.m_indices || m_face.m_indices->m_count < indexCount) {
        MEVertexIndexBuffer* indices = MECreateIndexBuffer(indexCount); // name guessed
        if (m_face.m_indices.m_ptr != indices) {
            if (m_face.m_indices.m_ptr) {
                m_face.m_indices.m_ptr->ReleaseCount();
                m_face.m_indices.m_ptr = NULL;
            }
            m_face.m_indices.m_ptr = indices;
            ((CRefHolder*) &m_face.m_indices)->AddRefHolder();
        }
    }
    m_face.m_vertexStart = 0;
    m_face.m_vertexCount = vertexCount;
    m_face.m_start = 0;
    m_face.m_count = indexCount;

    std::vector<float> widths; // name guessed: of each line
    std::vector<float> starts; // name guessed: where each line starts
    m_width = 0.0f;
    m_height = m_charHeight;
    float lineWidth = 0.0f; // name guessed
    for (i = 0; i < length; i++) {
        float advance = (m_proportional ? (float) m_font->GetCharWidth(m_text[i]) / cellWidth : 1.0f) * m_charWidth;
        if (m_kerning && i != length - 1) {
            advance -= (float) GetKerning(m_font, m_text[i], m_text[i + 1]) / cellWidth * m_charWidth;
        }
        if (m_text[i] == '\n') {
            m_height = (m_lineSpacing + m_height) + m_charHeight;
            AppendLine(widths, lineWidth);
            if (lineWidth > m_width) {
                m_width = lineWidth;
            }
            lineWidth = 0.0f;
        }
        else {
            lineWidth += advance + m_charSpacing;
        }
    }
    AppendLine(widths, lineWidth);
    if (lineWidth > m_width) {
        m_width = lineWidth;
    }

    float y = m_y;
    unsigned int line;   // name guessed
    switch (m_alignment) {
    case 0:
        for (line = 0; line < widths.size(); line++) {
            AppendLine(starts, m_x);
        }
        break;
    case 1:
        for (line = 0; line < widths.size(); line++) {
            AppendLine(starts, m_x - widths[line] * 0.5f);
        }
        break;
    case 2:
        y = m_y - m_height * 0.5f;
        break;
    case 3:
        for (line = 0; line < widths.size(); line++) {
            AppendLine(starts, m_x - widths[line] * 0.5f);
        }
        y = m_y - m_height * 0.5f;
        break;
    case 4:
        for (line = 0; line < widths.size(); line++) {
            AppendLine(starts, m_x - widths[line]);
        }
        break;
    }

    float x = starts[0]; // name guessed
    m_face.m_vertices->Lock(6);
    int quad = 0;        // name guessed
    int lineIndex = 0;   // name guessed
    for (i = 0; i < length; i++) {
        float advance = (m_proportional ? (float) m_font->GetCharWidth(m_text[i]) / cellWidth : 1.0f) * m_charWidth;
        if (m_kerning && i != length - 1) {
            advance -= (float) GetKerning(m_font, m_text[i], m_text[i + 1]) / cellWidth * m_charWidth;
        }
        if (m_text[i] == ' ') {
            x += advance + m_charSpacing;
        }
        else if (m_text[i] == '\n') {
            y = (y + m_lineSpacing) + m_charHeight;
            lineIndex++;
            x = starts[lineIndex];
        }
        else {
            MEVector2 uv(0.0f, 0.0f);    // name guessed
            MEVector2 uvEnd(0.0f, 0.0f); // name guessed
            GetCharCoords(m_font, m_text[i], uv, uvEnd);

            int index = quad * 6; // name guessed
            m_face.m_vertices->m_vertices[quad * 4 + 0] = (const MEVertex&) (const METextVertex&) METextVertex(
                MEVector3(x, y, 0.0f), m_topColor, uv
            );
            m_face.m_vertices->m_vertices[quad * 4 + 1] = (const MEVertex&) (const METextVertex&) METextVertex(
                MEVector3(x + m_charWidth, y, 0.0f), m_topColor, MEVector2(uvEnd.m_x, uv.m_y)
            );
            m_face.m_vertices->m_vertices[quad * 4 + 2] = (const MEVertex&) (const METextVertex&) METextVertex(
                MEVector3(x + m_charWidth, y + m_charHeight, 0.0f), m_bottomColor, uvEnd
            );
            m_face.m_vertices->m_vertices[quad * 4 + 3] = (const MEVertex&) (const METextVertexInlineNormal&) METextVertexInlineNormal(
                MEVector3(x, y + m_charHeight, 0.0f), m_bottomColor, MEVector2(uv.m_x, uvEnd.m_y)
            );

            m_face.m_indices->m_indices[index + 0] = quad * 4;
            m_face.m_indices->m_indices[index + 1] = quad * 4 + 1;
            m_face.m_indices->m_indices[index + 2] = quad * 4 + 3;
            m_face.m_indices->m_indices[index + 3] = quad * 4 + 1;
            m_face.m_indices->m_indices[index + 4] = quad * 4 + 2;
            m_face.m_indices->m_indices[index + 5] = quad * 4 + 3;
            quad++;
            x += advance + m_charSpacing;
        }
    }
    m_face.m_vertices->Unlock();
    m_hasLayout = true;
}



// Takes the new text and marks the control for a rebuild, unless the text
// stays the same.
// FUNCTION: GRACHTEN 0x0048cf70
void METextControl::SetText(CString p_text)
{
    if (m_text != p_text) {
        m_text = p_text;
        m_changed = true;
    }
}
