#include "library/newxstringerase.h"
#include "textboxcontrol.h"

#include <math.h>
#include "game.h"
#include "hudstyle.h"
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)
#include "engine/mematerial.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"

// The release of a cell's text control, written out in the destructor instead
// of through Clear. With the inline setter below it leaves CTextBoxControl::AddRow
// (0x004506a0) just enough inline budget to expand Release and call _Tidy.
template <>
inline MERefPtr<METextControl>::~MERefPtr()
{
    if (m_ptr) {
        m_ptr->Release();
        m_ptr = NULL;
    }
}

DECOMP_SIZE_ASSERT(CTextBoxLine, 0x20)
DECOMP_SIZE_ASSERT(CTextBoxUnk0x168, sizeof(std::vector<CTextBoxLine>))
DECOMP_SIZE_ASSERT(CTextBoxControl, 0x198)

// The texture coordinates of a 4 x 4 grid, in 128ths: the corners and edges
// of a frame. The last row divides where the others multiply.
// GLOBAL: GRACHTEN 0x00521c38
static MEVector2 g_unk0x521c38[16] = {
    MEVector2(0.0f, 0.0f) * 0.0078125f,
    MEVector2(3.0f, 0.0f) * 0.0078125f,
    MEVector2(124.0f, 0.0f) * 0.0078125f,
    MEVector2(126.0f, 0.0f) * 0.0078125f,
    MEVector2(0.0f, 3.0f) * 0.0078125f,
    MEVector2(3.0f, 3.0f) * 0.0078125f,
    MEVector2(124.0f, 3.0f) * 0.0078125f,
    MEVector2(126.0f, 3.0f) * 0.0078125f,
    MEVector2(0.0f, 123.0f) * 0.0078125f,
    MEVector2(3.0f, 123.0f) * 0.0078125f,
    MEVector2(124.0f, 123.0f) * 0.0078125f,
    MEVector2(126.0f, 123.0f) * 0.0078125f,
    MEVector2(0.0f, 127.0f) / 128.0f,
    MEVector2(3.0f, 127.0f) / 128.0f,
    MEVector2(124.0f, 127.0f) / 128.0f,
    MEVector2(126.0f, 127.0f) / 128.0f
};

// GLOBAL: GRACHTEN 0x00521c18
static MEVector2 g_unk0x521c18[4] = {
    MEVector2(0.0390625f, 0.1328125f),
    MEVector2(0.9453125f, 0.1328125f),
    MEVector2(0.0390625f, 0.9453125f),
    MEVector2(0.9453125f, 0.9453125f)
};

// GLOBAL: GRACHTEN 0x00521bf8
static MEVector2 g_unk0x521bf8[4] = {
    MEVector2(0.03125f, 0.03125f),
    MEVector2(0.9609375f, 0.03125f),
    MEVector2(0.03125f, 0.109375f),
    MEVector2(0.9609375f, 0.109375f)
};

// Takes p_object into p_ref through the out-of-line MERefPtr::Clear
// (0x0041b700) and AddRefHolder (0x00403f20). name guessed
template <class T>
inline void SetBuffer(MERefPtr<T>& p_ref, T* p_object)
{
    if (p_ref.m_ptr != p_object) {
#pragma inline_depth(0)
        p_ref.Clear();
        p_ref.m_ptr = p_object;
        p_ref.AddRefHolder();
#pragma inline_depth()
    }
}

// Like FrameVertex below, access one element of the frame's buffer. name guessed
static inline WORD& FrameIndex(MEVertexIndexBuffer* p_buffer, int p_index)
{
    return p_buffer->m_indices[p_index];
}

// Opens straight away, with no texts yet. The frame is a 4 x 4 grid of
// vertices: eight quads around the empty middle, and two more for the
// highlight bar. names guessed
// FUNCTION: GRACHTEN 0x0044f9e0
CTextBoxControl::CTextBoxControl(const char* p_texture, const char* p_alpha, const char* p_font, const MESize2& p_textSize, const MESize2& p_titleSize)
    : m_unk0xa0(1), m_unk0xa4(0.0f), m_position(0.0f, 0.0f), m_unk0xb0(false), m_unk0xb1(false),
      m_unk0xb8(1.0f, 1.0f), m_unk0xc0(0.0f, 0.0f, 0.0f), m_unk0xcc(0.01f, 0.01f), m_unk0x104(p_font),
      m_unk0x114(p_textSize.m_x), m_unk0x118(p_textSize.m_y), m_unk0x11c(p_titleSize.m_x), m_unk0x120(p_titleSize.m_y),
      m_unk0x124(0.0f), m_unk0x138(false), m_unk0x148(false), m_unk0x14c(-1), m_unk0x150(-1), m_unk0x160(false)
{
    MEMaterial material; // name guessed
    material.m_unk0x20 = p_texture;
    material.m_unk0x24 = p_alpha;
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 7;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    m_unk0xd4.m_unk0x04 = (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(material);
    SetBuffer(m_unk0xd4.m_vertices, MECreateVertexBuffer(24, true));
    SetBuffer(m_unk0xd4.m_indices, MECreateIndexBuffer(60));

    int count = 0; // name guessed
    for (int row = 0; row < 3; row++) {         // name guessed
        for (int column = 0; column < 3; column++) { // name guessed
            if (row == 1 && column == 1) {
                continue;
            }
            FrameIndex(m_unk0xd4.m_indices, count++) = column + row * 4;
            FrameIndex(m_unk0xd4.m_indices, count++) = column + row * 4 + 1;
            FrameIndex(m_unk0xd4.m_indices, count++) = column + row * 4 + 5;
            FrameIndex(m_unk0xd4.m_indices, count++) = column + row * 4;
            FrameIndex(m_unk0xd4.m_indices, count++) = column + row * 4 + 5;
            FrameIndex(m_unk0xd4.m_indices, count++) = column + row * 4 + 4;
        }
    }
    FrameIndex(m_unk0xd4.m_indices, count++) = 16;
    FrameIndex(m_unk0xd4.m_indices, count++) = 17;
    FrameIndex(m_unk0xd4.m_indices, count++) = 19;
    FrameIndex(m_unk0xd4.m_indices, count++) = 16;
    FrameIndex(m_unk0xd4.m_indices, count++) = 19;
    FrameIndex(m_unk0xd4.m_indices, count++) = 18;
    FrameIndex(m_unk0xd4.m_indices, count++) = 20;
    FrameIndex(m_unk0xd4.m_indices, count++) = 21;
    FrameIndex(m_unk0xd4.m_indices, count++) = 23;
    FrameIndex(m_unk0xd4.m_indices, count++) = 20;
    FrameIndex(m_unk0xd4.m_indices, count++) = 23;
    FrameIndex(m_unk0xd4.m_indices, count++) = 22;
    m_unk0xb0 = true;
}

// FUNCTION: GRACHTEN 0x0044fea0
CString CTextBoxControl::GetName()
{
    return "TextBoxControl";
}

// FUNCTION: GRACHTEN 0x00450070
void CTextBoxControl::FUN_00450070()
{
    m_unk0xa0 = 0;
    m_unk0xa4 = 0.0f;
}

// FUNCTION: GRACHTEN 0x00450080
void CTextBoxControl::FUN_00450080()
{
    m_unk0xa0 = 2;
    m_unk0xa4 = 0.0f;
}

// MEVector2's operator+ is out of line (engine/mevector2.cpp); the original
// adds the two sizes inline here. name guessed
static inline MEVector2 Sum(const MEVector2& p_a, const MEVector2& p_b)
{
    return MEVector2(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y);
}

// The menus call it to place the box. name guessed
// FUNCTION: GRACHTEN 0x004500a0
MEVector2 CTextBoxControl::GetSize()
{
    MEVector2 border(m_unk0xcc.m_x * 2.0f, m_unk0xcc.m_y * 2.0f); // name guessed
    return Sum(border, GetTextSize(true));
}

// The size of the lines and the space around the title; with p_withTitle
// at least as wide as the title. names guessed
// FUNCTION: GRACHTEN 0x004500f0
MEVector2 CTextBoxControl::GetTextSize(bool p_withTitle)
{
    float width = 0.0f;  // name guessed
    float height = 0.0f; // name guessed
    for (unsigned int i = 0; i < m_unk0x168.size(); i++) {
        width += m_unk0x168[i].m_unk0x08;
    }
    for (i = 0; i < m_unk0x178.size(); i++) {
        height += m_unk0x124 + m_unk0x118;
    }
    MESize2 size; // name guessed
    size.m_y = height + (m_unk0x128.size() == 0 ? 0.0f : m_unk0x124 * 2.0f + m_unk0x120);
    if (p_withTitle && m_unk0x138) {
        width = max(m_unk0x144 ? m_unk0x144->m_unk0x104 : 0.0f, width);
    }
    size.m_x = width;
    return MEVector2(size);
}

#pragma auto_inline(off) // the original calls it out of line
// The position of the cell at p_column and p_row: the box's position plus the
// border, the widths of the columns before it, the heights of the rows before
// it, and the space around the title. names guessed
// FUNCTION: GRACHTEN 0x00450200
MEVector2 CTextBoxControl::GetCellPosition(int p_column, int p_row)
{
    float x = (m_unk0xcc.m_x + m_position.m_x); // name guessed
    float y = (m_unk0xcc.m_y + m_position.m_y); // name guessed
    for (int i = 0; i < p_column; i++) {
        x += m_unk0x168[i].m_unk0x08;
    }
    for (i = 0; i < p_row; i++) {
        y += m_unk0x124 + m_unk0x118;
    }
    MESize2 position; // name guessed
    position.m_y = y + (m_unk0x128.size() == 0 ? 0.0f : m_unk0x124 * 2.0f + m_unk0x120);
    position.m_x = x;
    return MEVector2(position);
}
#pragma auto_inline(on)

// Moves the highlight to line p_index, or hides it for -1. The first time it
// shows, it starts at the line instead of sliding there. name guessed
// FUNCTION: GRACHTEN 0x00450290
void CTextBoxControl::SetHighlight(int p_index)
{
    m_unk0x150 = m_unk0x14c;
    m_unk0x14c = p_index;
    if (p_index < 0) {
        m_unk0x148 = false;
        return;
    }
    float top = m_unk0x128.size() == 0 ? 0.0f : m_unk0x124 * 2.0f + m_unk0x120; // name guessed
    m_unk0x158 = top + m_unk0x118 * 0.5f;
    for (int i = 0; i < p_index; i++) {
        m_unk0x158 += m_unk0x118;
        m_unk0x158 += m_unk0x124;
    }
    if (!m_unk0x148) {
        m_unk0x154 = m_unk0x158;
        m_unk0x15c = 0.0f;
    }
    m_unk0x148 = true;
}

// GLOBAL: GRACHTEN 0x004ed9b4
static const float g_titleScale = 0.003125f; // name guessed

// FUNCTION: GRACHTEN 0x00450330
void CTextBoxControl::SetTitle(const std::string& p_title, bool p_show)
{
    m_unk0x128 = p_title;
    m_unk0x138 = p_show;
    if (m_unk0x144) {
        m_unk0x144->VTable0x04();
        if (m_unk0x144) {
            m_unk0x144->ReleaseCount();
            m_unk0x144.m_ptr = NULL;
        }
    }
    if (p_title.size() != 0) {
        m_unk0x144 = new METextControl(
            0.0f, 0.0f, m_unk0x11c, m_unk0x120, g_titleScale, p_title.c_str(), g_colorWhite, m_unk0x104.c_str(),
            true, false, 1
        );
        m_unk0x144->SetColors(m_unk0x139, m_unk0x13d);
    }
    m_unk0xb0 = true;
}

// Has the box draw everything once more. name guessed
static inline void Invalidate(CTextBoxControl* p_control)
{
    p_control->m_unk0xb0 = true;
}

// Adds a column, with an empty line in it for each row. names guessed
// FUNCTION: GRACHTEN 0x00450490
void CTextBoxControl::AddColumn(float p_width, int p_align, bool p_unk)
{
    CTextBoxUnk0x168 column; // name guessed
    column.m_unk0x00 = p_align;
    column.m_unk0x04 = p_unk;
    column.m_unk0x08 = p_width;
    column.m_unk0x0c = p_width;
    m_unk0x168.push_back(column);
    std::vector<CTextBoxLine> lines; // name guessed
    for (unsigned int i = 0; i < m_unk0x178.size(); i++) {
        lines.push_back(CTextBoxLine());
    }
    m_unk0x188.push_back(lines);
    Invalidate(this);
}

// Adds a row with its two colours, and an empty line for it in each column.
// names guessed
// FUNCTION: GRACHTEN 0x004506a0
void CTextBoxControl::AddRow(const MEColor& p_a, const MEColor& p_b, bool p_unk)
{
    CTextBoxUnk0x178 row; // name guessed
    row.m_unk0x00 = p_a;
    row.m_unk0x04 = p_b;
    row.m_unk0x08 = p_unk;
    m_unk0x178.push_back(row);
    for (unsigned int i = 0; i < m_unk0x168.size(); i++) {
        m_unk0x188[i].push_back(CTextBoxLine());
    }
    Invalidate(this);
}

// Assigns the text control through the out-of-line reference operations. name guessed
static inline void AssignTextReference(CRefHolder* p_holder, MEReferencable* p_reference)
{
    if (p_holder->m_unk0x00 != p_reference) {
        if (p_holder->m_unk0x00) {
            p_holder->m_unk0x00->ReleaseCount();
        }
        p_holder->m_unk0x00 = p_reference;
        p_holder->AddRefHolder();
    }
}

// The current width of a text control. name guessed
static inline float GetTextWidth(const METextControl* p_text)
{
    return p_text->m_unk0x104;
}

// Sets a cell's text and updates the column width. name guessed
// FUNCTION: GRACHTEN 0x004507d0
void CTextBoxControl::SetCell(int p_column, int p_row, const std::string& p_text)
{
    m_unk0x188[p_column][p_row].m_text = p_text;
    if (!p_text.empty()) {
        if (!m_unk0x188[p_column][p_row].m_unk0x10) {
            int align = 0; // name guessed
            switch (m_unk0x168[p_column].m_unk0x00) {
            case 1:
                align = 4;
                break;
            case 2:
                align = 1;
                break;
            }
            m_unk0x188[p_column][p_row].m_unk0x10 = new METextControl(
                0.0f, 0.0f, m_unk0x114, m_unk0x118, g_titleScale, p_text.c_str(), g_colorWhite, m_unk0x104.c_str(),
                true, false, align
            );
            m_unk0x188[p_column][p_row].m_unk0x10->SetColors(m_unk0x178[p_row].m_unk0x00, m_unk0x178[p_row].m_unk0x04);
        }
        else {
            m_unk0x188[p_column][p_row].m_unk0x10->SetText(p_text.c_str());
        }
    }
    else if (m_unk0x188[p_column][p_row].m_unk0x10) {
        m_unk0x188[p_column][p_row].m_unk0x10->VTable0x04();
        AssignTextReference((CRefHolder*) &m_unk0x188[p_column][p_row].m_unk0x10, NULL);
    }
    if (m_unk0x168[p_column].m_unk0x04) {
        m_unk0x168[p_column].m_unk0x08 = m_unk0x168[p_column].m_unk0x0c;
        for (unsigned int i = 0; i < m_unk0x178.size(); i++) {
            METextControl* text = m_unk0x188[p_column][i].m_unk0x10; // name guessed
            if (text) {
                float& width = m_unk0x168[p_column].m_unk0x08; // name guessed
                if (GetTextWidth(text) > width) {
                    width = GetTextWidth(text);
                }
            }
        }
    }
    m_unk0xb0 = true;
}

// FUNCTION: GRACHTEN 0x00450a70
void CTextBoxControl::SetRowColors(int p_row, const MEColor& p_a, const MEColor& p_b)
{
    m_unk0x178[p_row].m_unk0x00 = p_a;
    m_unk0x178[p_row].m_unk0x04 = p_b;
    for (unsigned int j = 0; j < m_unk0x168.size(); j++) {
        METextControl* text = m_unk0x188[j][p_row].m_unk0x10; // name guessed
        if (text) {
            text->SetColors(m_unk0x178[p_row].m_unk0x00, m_unk0x178[p_row].m_unk0x04);
        }
    }
}

// FUNCTION: GRACHTEN 0x00450b10
void CTextBoxControl::SetRealTime(bool p_realTime)
{
    m_unk0xb1 = p_realTime;
    if (p_realTime) {
        m_unk0xb4 = GetTickCount();
    }
}

// The timings of opening and closing the box. names guessed
// GLOBAL: GRACHTEN 0x004ed99c
static const float g_openTime = 0.5f;

// GLOBAL: GRACHTEN 0x004ed9a0
static const float g_openWobble = 1.0f;

// GLOBAL: GRACHTEN 0x004ed9a4
static const float g_openSpeed = 12.566371f;

// GLOBAL: GRACHTEN 0x004ed9a8
static const float g_closeTime = 0.5f;

// GLOBAL: GRACHTEN 0x004ed9ac
static const float g_closeSpin = 12.566371f;

// GLOBAL: GRACHTEN 0x004ed9b0
static const float g_closeGrow = 0.5f;

// FUNCTION: GRACHTEN 0x00450b40
void CTextBoxControl::VTable0x08()
{
    float time; // name guessed: seconds since the last frame
    if (m_unk0xb1) {
        DWORD now = GetTickCount(); // name guessed
        time = min(0.5f, (now - m_unk0xb4) * 0.001f);
        m_unk0xb4 = now;
    }
    else {
        time = min(0.5f, g_game->m_frameTime * 0.001f);
    }

    switch (m_unk0xa0) {
    case 0: {
        m_unk0xa4 += time;
        float left = max(0.0f, g_openTime - m_unk0xa4); // name guessed
        m_unk0xb8.m_x = m_unk0xb8.m_y = sin(4.712389f - m_unk0xa4 * g_openSpeed) * (left / g_openTime * g_openWobble) + 1.0;
        if (m_unk0xa4 >= g_openTime) {
            m_unk0xb8 = MEVector2(1.0f, 1.0f);
            m_unk0xc0 = MEVector3(0.0f, 0.0f, 0.0f);
            m_unk0xa0 = 1;
            m_unk0xa4 = 0.0f;
        }
        break;
    }
    case 2: {
        m_unk0xa4 += time;
        float left = max(0.0f, g_closeTime - m_unk0xa4); // name guessed
        m_unk0xb8.m_x = m_unk0xb8.m_y = left / g_closeTime;
        m_unk0xc0.m_z += g_closeSpin * time;
        m_position.m_y += g_closeGrow * time;
        if (m_unk0xa4 >= g_closeTime) {
            VTable0x04();
        }
        break;
    }
    }

    if (m_unk0x148) {
        float step = min(1.0f, time * 10.0f); // name guessed
        m_unk0x154 += (m_unk0x158 - m_unk0x154) * step;
        m_unk0x15c = m_unk0x118;
    }
}

// Passing the control as the last argument keeps it in EDI while VC6
// constructs and multiplies the transforms.
static inline void SetCellMatrix(const METransform& p_matrix, MEControl* p_control) // name guessed
{
    p_control->m_matrix = p_matrix;
}

// FUNCTION: GRACHTEN 0x00450db0
void CTextBoxControl::VTable0x0c()
{
    MEVector2 size = GetTextSize(true) + m_unk0xcc * 2.0f; // name guessed
    METransform matrix = METransform(m_unk0xc0, MEVector3(0.0f, 0.0f, 0.0f)) * METransform(m_unk0xb8.m_x, m_unk0xb8.m_y, 1.0f); // name guessed
    matrix = METransform(MEVector3(size.m_x * 0.5f + m_position.m_x, size.m_y * 0.5f + m_position.m_y, 0.0f)) * matrix;
    if (m_unk0xb0 || m_unk0x148) {
        UpdateFrame();
    }
    g_unk0x522e6c->FUN_00478ce0(1, 1);
    g_unk0x522e6c->VTable0x18(matrix);
    g_unk0x522e6c->DrawFace(&m_unk0xd4);
    g_unk0x522e6c->FUN_00478ce0(0, 1);
    if (m_unk0xb0 || (m_unk0x148 && m_unk0x160)) {
        FUN_00451880();
    }
    if (m_unk0x144) {
        m_unk0x144->m_matrix = matrix;
        m_unk0x144->VTable0x0c();
    }
    for (unsigned int i = 0; i < m_unk0x178.size(); i++) {
        for (unsigned int j = 0; j < m_unk0x168.size(); j++) {
            if (m_unk0x188[j][i].m_unk0x10) {
                SetCellMatrix(matrix * METransform(m_unk0x188[j][i].m_unk0x14), m_unk0x188[j][i].m_unk0x10);
                m_unk0x188[j][i].m_unk0x10->VTable0x0c();
            }
        }
    }
    m_unk0xb0 = false;
}

// MEVertex's twin for the frame. The exe builds every vertex here as a
// temporary whose members are copied through the out-of-line constructors
// 0x00419e20, 0x00404520 (engine/methreedwords.h) and 0x0043ad50
// (game/unknowns.cpp): MEVertex's own
// inline constructor as VC6 cut it by the inline budget (MEVertex in
// engine/mevertexbuffer.h). name guessed
// The zeroing default constructor of the original's MEVector3; where the
// budget cuts it, the linker folds it with CThreeDwords' (0x00404520).
struct CFrameNormal { // SIZE 0x0c, name guessed
    CFrameNormal() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0) {}

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
    float m_unk0x08; // 0x08
};

// The texture coordinate's copy constructor, out of line where the budget
// cuts it (0x0043ad50).
struct CFrameTexCoord { // SIZE 0x08, name guessed
    CFrameTexCoord(const CFrameTexCoord& p_other) : m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04) {}

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
};

// The same normal with its zeroing forced into the vertex constructor. name guessed
struct CFrameZeroNormal { // SIZE 0x0c, name guessed
    __forceinline CFrameZeroNormal() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0) {}

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
    float m_unk0x08; // 0x08
};

struct CFrameVertex { // SIZE 0x24, name guessed
    CFrameVertex(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_color(p_color), m_texCoord((const CFrameTexCoord&) p_texCoord)
    {
    }

    MEVector3 m_position;      // 0x00
    CFrameNormal m_normal;     // 0x0c
    MEColor m_color;           // 0x18
    CFrameTexCoord m_texCoord; // 0x1c
};

struct CFrameVertexZero { // SIZE 0x24, name guessed
    CFrameVertexZero(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_normal(), m_color(p_color), m_texCoord((const CFrameTexCoord&) p_texCoord)
    {
    }

    MEVector3 m_position;       // 0x00
    CFrameZeroNormal m_normal;  // 0x0c
    MEColor m_color;            // 0x18
    CFrameTexCoord m_texCoord;  // 0x1c
};

// Vertex p_index of p_buffer, as the frame's vertex. name guessed
static inline CFrameVertex& FrameVertex(MEVertexBuffer* p_buffer, int p_index)
{
    return ((CFrameVertex*) p_buffer->m_vertices)[p_index];
}

static inline CFrameVertexZero& FrameVertexZero(MEVertexBuffer* p_buffer, int p_index)
{
    return ((CFrameVertexZero*) p_buffer->m_vertices)[p_index];
}

// name guessed
static inline bool HighlightShown(CTextBoxControl* p_box)
{
    return p_box->m_unk0x148;
}

// Fills the frame's vertices: the 4 x 4 grid around the text, the text's
// own rectangle, and the highlight bar under the highlighted line (a sliver
// at the left when nothing is highlighted). names guessed
// FUNCTION: GRACHTEN 0x00451050
void CTextBoxControl::UpdateFrame()
{
    if (m_unk0xd4.m_vertices.m_ptr && m_unk0xd4.m_unk0x04.m_ptr
        && ((MEMaterial*) m_unk0xd4.m_unk0x04.m_ptr)->m_unk0x50.m_ptr) {

        MEVector2 text = GetTextSize(true);                    // name guessed
        MEVector2 size = GetTextSize(true) + m_unk0xcc * 2.0f; // name guessed
        m_unk0xd4.m_vertices->VTable0x0c(6);
        int n = 0;     // name guessed
        MEVector3 pos; // name guessed
        pos.m_z = 0.0f;
        for (int row = 0; row < 4; row++) {
            pos.m_y = size.m_y * -0.5f;
            switch (row) {
            case 0:
                pos.m_y += 0.0f;
                break;
            case 1:
                pos.m_y += m_unk0xcc.m_y;
                break;
            case 2:
                pos.m_y += text.m_y + m_unk0xcc.m_y;
                break;
            case 3:
                pos.m_y += m_unk0xcc.m_y * 2.0f + text.m_y;
                break;
            }
            for (int column = 0; column < 4; column++) {
                pos.m_x = size.m_x * -0.5f;
                switch (column) {
                case 0:
                    pos.m_x += 0.0f;
                    break;
                case 1:
                    pos.m_x += m_unk0xcc.m_x;
                    break;
                case 2:
                    pos.m_x = text.m_x + pos.m_x + m_unk0xcc.m_x;
                    break;
                case 3:
                    pos.m_x += m_unk0xcc.m_x * 2.0f + text.m_x;
                    break;
                }
                FrameVertexZero(m_unk0xd4.m_vertices, n++) =
                    CFrameVertexZero(pos, g_colorWhite, g_unk0x521c38[row * 4 + column]);
            }
        }

        pos = MEVector3(size.m_x * -0.5f, size.m_y * -0.5f, 0.0f);
        FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(m_unk0xcc.m_x, m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521c18[0]);
        FrameVertexZero(m_unk0xd4.m_vertices, n++) = CFrameVertexZero(MEVector3(text.m_x + m_unk0xcc.m_x, m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521c18[1]);
        FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(m_unk0xcc.m_x, text.m_y + m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521c18[2]);
        FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(text.m_x + m_unk0xcc.m_x, text.m_y + m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521c18[3]);

        pos = MEVector3(size.m_x * -0.5f, m_unk0x154 - size.m_y * 0.5f - m_unk0x15c * 0.5f, 0.0f);
        if (HighlightShown(this)) {
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(m_unk0xcc.m_x, m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521bf8[0]);
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(text.m_x + m_unk0xcc.m_x, m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521bf8[1]);
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(m_unk0xcc.m_x, m_unk0x15c + m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521bf8[2]);
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(text.m_x + m_unk0xcc.m_x, m_unk0x15c + m_unk0xcc.m_y, 0.0f) + pos, g_colorWhite, g_unk0x521bf8[3]);
        }
        else {
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(0.0f, 0.0f, 0.0f) + pos, g_colorWhite, g_unk0x521bf8[0]);
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(pos - MEVector3(0.1f, 0.0f, 0.0f), g_colorWhite, g_unk0x521bf8[1]);
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(MEVector3(0.0f, 0.0f, 0.0f) + pos, g_colorWhite, g_unk0x521bf8[2]);
            FrameVertex(m_unk0xd4.m_vertices, n++) = CFrameVertex(pos - MEVector3(0.1f, 0.0f, 0.0f), g_colorWhite, g_unk0x521bf8[3]);
        }
        m_unk0xd4.m_vertices->VTable0x10();
    }
}

// Both column arrays advance by 0x10 bytes. Use the same byte offset
// for both, reloading their bases after GetCellPosition as the exe does.
// Names guessed.
template <class T>
static inline T& ColumnAt(std::vector<T>& p_columns, unsigned long p_offset)
{
    return *(T*) ((char*) p_columns.begin() + p_offset);
}

// FUNCTION: GRACHTEN 0x00451880
void CTextBoxControl::FUN_00451880()
{
    if (m_unk0x148 && m_unk0x160 && m_unk0x14c != m_unk0x150) {
        if (m_unk0x150 >= 0 && m_unk0x150 < m_unk0x178.size()) {
            for (unsigned int j = 0; j < m_unk0x168.size(); j++) {
                METextControl* text = m_unk0x188[j][m_unk0x150].m_unk0x10; // name guessed
                if (text) {
                    text->SetColors(m_unk0x178[m_unk0x150].m_unk0x00, m_unk0x178[m_unk0x150].m_unk0x04);
                }
            }
        }
        m_unk0x150 = m_unk0x14c;
        if (m_unk0x14c >= 0 && m_unk0x14c < m_unk0x178.size() && m_unk0x178[m_unk0x14c].m_unk0x08) {
            for (unsigned int j = 0; j < m_unk0x168.size(); j++) {
                METextControl* text = m_unk0x188[j][m_unk0x14c].m_unk0x10; // name guessed
                if (text) {
                    text->SetColors(m_unk0x161, m_unk0x161);
                }
            }
        }
    }

    if (m_unk0xb0) {
        MEVector2 size = GetTextSize(true) + MEVector2(m_unk0xcc.m_x * 2.0f, m_unk0xcc.m_y * 2.0f); // name guessed
        if (m_unk0x144) {
            MEVector2 offset(GetTextSize(true).m_x * 0.5f, m_unk0x124); // name guessed
            MEVector2 pos = Sum(MEVector2((m_position.m_x) + m_unk0xcc.m_x, m_unk0xcc.m_y + m_position.m_y), offset); // name guessed
            m_unk0x144->SetPosition(pos.m_x - m_position.m_x - size.m_x * 0.5f, pos.m_y - m_position.m_y - size.m_y * 0.5f);
        }
        float indent = 0.0f; // name guessed: centres the texts under a wider title
        if (m_unk0x138) {
            float titleWidth = m_unk0x144 ? (m_unk0x144->m_unk0x104) : 0.0f; // name guessed
            float spare = (titleWidth - GetTextSize(false).m_x) * 0.5f; // name guessed
            indent = max(0.0f, spare);
        }
        for (unsigned int i = 0; i < m_unk0x178.size(); i++) {
            unsigned int j = 0; // name guessed
            unsigned long columnOffset = 0; // name guessed
            for (; j < m_unk0x168.size(); j++, columnOffset += sizeof(CTextBoxUnk0x168)) {
                if (ColumnAt(m_unk0x188, columnOffset)[i].m_unk0x10) {
                    MEVector2 pos = Sum(MEVector2(indent, 0.0f), GetCellPosition(j, i)); // name guessed
                    switch (ColumnAt(m_unk0x168, columnOffset).m_unk0x00) {
                    case 1:
                        pos.m_x += ColumnAt(m_unk0x168, columnOffset).m_unk0x08;
                        break;
                    case 2:
                        pos.m_x += ColumnAt(m_unk0x168, columnOffset).m_unk0x08 * 0.5f;
                        break;
                    }
                    ColumnAt(m_unk0x188, columnOffset)[i].m_unk0x14 =
                        MEVector3(pos.m_x - m_position.m_x - size.m_x * 0.5f, pos.m_y - m_position.m_y - size.m_y * 0.5f, 0.0f);
                }
            }
        }
    }
}

// The out-of-line destructor of the line lists at 0x188 (0x00451c80, claimed
// in the header), which the constructor's unwind code calls. name guessed
#pragma inline_depth(0)
void FUN_text_box_lines_dtor_holder(std::vector<std::vector<CTextBoxLine> >* p_lines) // name guessed
{
    p_lines->~vector();
}
#pragma inline_depth()

// METextControl's distance, which the exe folds this with.
float CTextBoxControl::VTable0x1c()
{
    return -10999.0f;
}
