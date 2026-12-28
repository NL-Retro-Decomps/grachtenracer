/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
DECOMP_SIZE_ASSERT(CTextBoxColumn, sizeof(std::vector<CTextBoxLine>))
DECOMP_SIZE_ASSERT(CTextBoxControl, 0x198)

// The texture coordinates of a 4 x 4 grid, in 128ths: the corners and edges
// of a frame. The last row divides where the others multiply.
// GLOBAL: GRACHTEN 0x00521c38
static MEVector2 g_frameTexCoords[16] = {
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
static MEVector2 g_middleTexCoords[4] = {
    MEVector2(0.0390625f, 0.1328125f),
    MEVector2(0.9453125f, 0.1328125f),
    MEVector2(0.0390625f, 0.9453125f),
    MEVector2(0.9453125f, 0.9453125f)
};

// GLOBAL: GRACHTEN 0x00521bf8
static MEVector2 g_highlightTexCoords[4] = {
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
    : m_mode(1), m_modeTime(0.0f), m_position(0.0f, 0.0f), m_changed(false), m_realTime(false),
      m_scale(1.0f, 1.0f), m_rotation(0.0f, 0.0f, 0.0f), m_border(0.01f, 0.01f), m_font(p_font),
      m_charWidth(p_textSize.m_x), m_charHeight(p_textSize.m_y), m_titleCharWidth(p_titleSize.m_x), m_titleCharHeight(p_titleSize.m_y),
      m_lineSpace(0.0f), m_showTitle(false), m_highlighted(false), m_highlight(-1), m_lastHighlight(-1), m_recolorsHighlight(false)
{
    MEMaterial material; // name guessed
    material.m_textureFilename = p_texture;
    material.m_alphaFilename = p_alpha;
    material.m_depthTest = false;
    material.m_depthWrite = false;
    material.m_textureEffect = 7;
    material.m_skipLevels = 0;
    material.m_disableFog = true;
    m_face.m_material = (MERefPtr<MEFaceMaterial>&) (const MERefPtr<MEReferencable>&) MELoadMaterial(material);
    SetBuffer(m_face.m_vertices, MECreateVertexBuffer(24, true));
    SetBuffer(m_face.m_indices, MECreateIndexBuffer(60));

    int count = 0; // name guessed
    for (int row = 0; row < 3; row++) {         // name guessed
        for (int column = 0; column < 3; column++) { // name guessed
            if (row == 1 && column == 1) {
                continue;
            }
            FrameIndex(m_face.m_indices, count++) = column + row * 4;
            FrameIndex(m_face.m_indices, count++) = column + row * 4 + 1;
            FrameIndex(m_face.m_indices, count++) = column + row * 4 + 5;
            FrameIndex(m_face.m_indices, count++) = column + row * 4;
            FrameIndex(m_face.m_indices, count++) = column + row * 4 + 5;
            FrameIndex(m_face.m_indices, count++) = column + row * 4 + 4;
        }
    }
    FrameIndex(m_face.m_indices, count++) = 16;
    FrameIndex(m_face.m_indices, count++) = 17;
    FrameIndex(m_face.m_indices, count++) = 19;
    FrameIndex(m_face.m_indices, count++) = 16;
    FrameIndex(m_face.m_indices, count++) = 19;
    FrameIndex(m_face.m_indices, count++) = 18;
    FrameIndex(m_face.m_indices, count++) = 20;
    FrameIndex(m_face.m_indices, count++) = 21;
    FrameIndex(m_face.m_indices, count++) = 23;
    FrameIndex(m_face.m_indices, count++) = 20;
    FrameIndex(m_face.m_indices, count++) = 23;
    FrameIndex(m_face.m_indices, count++) = 22;
    m_changed = true;
}

// FUNCTION: GRACHTEN 0x0044fea0
CString CTextBoxControl::GetName()
{
    return "TextBoxControl";
}

// FUNCTION: GRACHTEN 0x00450070
void CTextBoxControl::Open()
{
    m_mode = 0;
    m_modeTime = 0.0f;
}

// FUNCTION: GRACHTEN 0x00450080
void CTextBoxControl::Close()
{
    m_mode = 2;
    m_modeTime = 0.0f;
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
    MEVector2 border(m_border.m_x * 2.0f, m_border.m_y * 2.0f); // name guessed
    return Sum(border, GetTextSize(true));
}

// The size of the lines and the space around the title; with p_withTitle
// at least as wide as the title. names guessed
// FUNCTION: GRACHTEN 0x004500f0
MEVector2 CTextBoxControl::GetTextSize(bool p_withTitle)
{
    float width = 0.0f;  // name guessed
    float height = 0.0f; // name guessed
    unsigned int i;
    for (i = 0; i < m_columns.size(); i++) {
        width += m_columns[i].m_width;
    }
    for (i = 0; i < m_rows.size(); i++) {
        height += m_lineSpace + m_charHeight;
    }
    MESize2 size; // name guessed
    size.m_y = height + (m_title.size() == 0 ? 0.0f : m_lineSpace * 2.0f + m_titleCharHeight);
    if (p_withTitle && m_showTitle) {
        width = max(m_titleText ? m_titleText->m_width : 0.0f, width);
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
    float x = (m_border.m_x + m_position.m_x); // name guessed
    float y = (m_border.m_y + m_position.m_y); // name guessed
    int i;
    for (i = 0; i < p_column; i++) {
        x += m_columns[i].m_width;
    }
    for (i = 0; i < p_row; i++) {
        y += m_lineSpace + m_charHeight;
    }
    MESize2 position; // name guessed
    position.m_y = y + (m_title.size() == 0 ? 0.0f : m_lineSpace * 2.0f + m_titleCharHeight);
    position.m_x = x;
    return MEVector2(position);
}
#pragma auto_inline(on)

// Moves the highlight to line p_index, or hides it for -1. The first time it
// shows, it starts at the line instead of sliding there. name guessed
// FUNCTION: GRACHTEN 0x00450290
void CTextBoxControl::SetHighlight(int p_index)
{
    m_lastHighlight = m_highlight;
    m_highlight = p_index;
    if (p_index < 0) {
        m_highlighted = false;
        return;
    }
    float top = m_title.size() == 0 ? 0.0f : m_lineSpace * 2.0f + m_titleCharHeight;
    m_highlightTargetY = top + m_charHeight * 0.5f;
    for (int i = 0; i < p_index; i++) {
        m_highlightTargetY += m_charHeight;
        m_highlightTargetY += m_lineSpace;
    }
    if (!m_highlighted) {
        m_highlightY = m_highlightTargetY;
        m_highlightHeight = 0.0f;
    }
    m_highlighted = true;
}

// GLOBAL: GRACHTEN 0x004ed9b4
static const float g_titleScale = 0.003125f; // name guessed

// FUNCTION: GRACHTEN 0x00450330
void CTextBoxControl::SetTitle(const std::string& p_title, bool p_show)
{
    m_title = p_title;
    m_showTitle = p_show;
    if (m_titleText) {
        m_titleText->Kill();
        if (m_titleText) {
            m_titleText->ReleaseCount();
            m_titleText.m_ptr = NULL;
        }
    }
    if (p_title.size() != 0) {
        m_titleText = new METextControl(
            0.0f, 0.0f, m_titleCharWidth, m_titleCharHeight, g_titleScale, p_title.c_str(), g_colorWhite, m_font.c_str(),
            true, false, 1
        );
        m_titleText->SetColors(m_titleTopColor, m_titleBottomColor);
    }
    m_changed = true;
}

// Has the box draw everything once more. name guessed
static inline void Invalidate(CTextBoxControl* p_control)
{
    p_control->m_changed = true;
}

// Adds a column, with an empty line in it for each row. names guessed
// FUNCTION: GRACHTEN 0x00450490
void CTextBoxControl::AddColumn(float p_width, int p_align, bool p_autoWidth)
{
    CTextBoxColumn column; // name guessed
    column.m_align = p_align;
    column.m_autoWidth = p_autoWidth;
    column.m_width = p_width;
    column.m_minWidth = p_width;
    m_columns.push_back(column);
    std::vector<CTextBoxLine> lines; // name guessed
    for (unsigned int i = 0; i < m_rows.size(); i++) {
        lines.push_back(CTextBoxLine());
    }
    m_cells.push_back(lines);
    Invalidate(this);
}

// Adds a row with its two colours, and an empty line for it in each column.
// names guessed
// FUNCTION: GRACHTEN 0x004506a0
void CTextBoxControl::AddRow(const MEColor& p_topColor, const MEColor& p_bottomColor, bool p_canHighlight)
{
    CTextBoxRow row; // name guessed
    row.m_topColor = p_topColor;
    row.m_bottomColor = p_bottomColor;
    row.m_canHighlight = p_canHighlight;
    m_rows.push_back(row);
    for (unsigned int i = 0; i < m_columns.size(); i++) {
        m_cells[i].push_back(CTextBoxLine());
    }
    Invalidate(this);
}

// Assigns the text control through the out-of-line reference operations. name guessed
static inline void AssignTextReference(CRefHolder* p_holder, MEReferencable* p_reference)
{
    if (p_holder->m_ptr != p_reference) {
        if (p_holder->m_ptr) {
            p_holder->m_ptr->ReleaseCount();
        }
        p_holder->m_ptr = p_reference;
        p_holder->AddRefHolder();
    }
}

// The current width of a text control. name guessed
static inline float GetTextWidth(const METextControl* p_text)
{
    return p_text->m_width;
}

// Sets a cell's text and updates the column width. name guessed
// FUNCTION: GRACHTEN 0x004507d0
void CTextBoxControl::SetCell(int p_column, int p_row, const std::string& p_text)
{
    m_cells[p_column][p_row].m_text = p_text;
    if (!p_text.empty()) {
        if (!m_cells[p_column][p_row].m_control) {
            int align = 0; // name guessed
            switch (m_columns[p_column].m_align) {
            case 1:
                align = 4;
                break;
            case 2:
                align = 1;
                break;
            }
            m_cells[p_column][p_row].m_control = new METextControl(
                0.0f, 0.0f, m_charWidth, m_charHeight, g_titleScale, p_text.c_str(), g_colorWhite, m_font.c_str(),
                true, false, align
            );
            m_cells[p_column][p_row].m_control->SetColors(m_rows[p_row].m_topColor, m_rows[p_row].m_bottomColor);
        }
        else {
            m_cells[p_column][p_row].m_control->SetText(p_text.c_str());
        }
    }
    else if (m_cells[p_column][p_row].m_control) {
        m_cells[p_column][p_row].m_control->Kill();
        AssignTextReference((CRefHolder*) &m_cells[p_column][p_row].m_control, NULL);
    }
    if (m_columns[p_column].m_autoWidth) {
        m_columns[p_column].m_width = m_columns[p_column].m_minWidth;
        for (unsigned int i = 0; i < m_rows.size(); i++) {
            METextControl* text = m_cells[p_column][i].m_control;
            if (text) {
                float& width = m_columns[p_column].m_width;
                if (GetTextWidth(text) > width) {
                    width = GetTextWidth(text);
                }
            }
        }
    }
    m_changed = true;
}

// FUNCTION: GRACHTEN 0x00450a70
void CTextBoxControl::SetRowColors(int p_row, const MEColor& p_a, const MEColor& p_b)
{
    m_rows[p_row].m_topColor = p_a;
    m_rows[p_row].m_bottomColor = p_b;
    for (unsigned int j = 0; j < m_columns.size(); j++) {
        METextControl* text = m_cells[j][p_row].m_control;
        if (text) {
            text->SetColors(m_rows[p_row].m_topColor, m_rows[p_row].m_bottomColor);
        }
    }
}

// FUNCTION: GRACHTEN 0x00450b10
void CTextBoxControl::SetRealTime(bool p_realTime)
{
    m_realTime = p_realTime;
    if (p_realTime) {
        m_lastTick = GetTickCount();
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
void CTextBoxControl::Update()
{
    float time; // name guessed: seconds since the last frame
    if (m_realTime) {
        DWORD now = GetTickCount(); // name guessed
        time = min(0.5f, (now - m_lastTick) * 0.001f);
        m_lastTick = now;
    }
    else {
        time = min(0.5f, g_game->m_frameTime * 0.001f);
    }

    switch (m_mode) {
    case 0: {
        m_modeTime += time;
        float left = max(0.0f, g_openTime - m_modeTime); // name guessed
        m_scale.m_x = m_scale.m_y = sin(4.712389f - m_modeTime * g_openSpeed) * (left / g_openTime * g_openWobble) + 1.0;
        if (m_modeTime >= g_openTime) {
            m_scale = MEVector2(1.0f, 1.0f);
            m_rotation = MEVector3(0.0f, 0.0f, 0.0f);
            m_mode = 1;
            m_modeTime = 0.0f;
        }
        break;
    }
    case 2: {
        m_modeTime += time;
        float left = max(0.0f, g_closeTime - m_modeTime); // name guessed
        m_scale.m_x = m_scale.m_y = left / g_closeTime;
        m_rotation.m_z += g_closeSpin * time;
        m_position.m_y += g_closeGrow * time;
        if (m_modeTime >= g_closeTime) {
            Kill();
        }
        break;
    }
    }

    if (m_highlighted) {
        float step = min(1.0f, time * 10.0f); // name guessed
        m_highlightY += (m_highlightTargetY - m_highlightY) * step;
        m_highlightHeight = m_charHeight;
    }
}

// Passing the control as the last argument keeps it in EDI while VC6
// constructs and multiplies the transforms.
static inline void SetCellMatrix(const METransform& p_matrix, MEControl* p_control) // name guessed
{
    p_control->m_matrix = p_matrix;
}

// FUNCTION: GRACHTEN 0x00450db0
void CTextBoxControl::Draw()
{
    MEVector2 size = GetTextSize(true) + m_border * 2.0f; // name guessed
    METransform matrix = METransform(m_rotation, MEVector3(0.0f, 0.0f, 0.0f)) * METransform(m_scale.m_x, m_scale.m_y, 1.0f); // name guessed
    matrix = METransform(MEVector3(size.m_x * 0.5f + m_position.m_x, size.m_y * 0.5f + m_position.m_y, 0.0f)) * matrix;
    if (m_changed || m_highlighted) {
        UpdateFrame();
    }
    g_3dAPI->SetScreenSpace(1, 1);
    g_3dAPI->SetModelTransform(matrix);
    g_3dAPI->DrawFace(&m_face);
    g_3dAPI->SetScreenSpace(0, 1);
    if (m_changed || (m_highlighted && m_recolorsHighlight)) {
        PlaceTexts();
    }
    if (m_titleText) {
        m_titleText->m_matrix = matrix;
        m_titleText->Draw();
    }
    for (unsigned int i = 0; i < m_rows.size(); i++) {
        for (unsigned int j = 0; j < m_columns.size(); j++) {
            if (m_cells[j][i].m_control) {
                SetCellMatrix(matrix * METransform(m_cells[j][i].m_position), m_cells[j][i].m_control);
                m_cells[j][i].m_control->Draw();
            }
        }
    }
    m_changed = false;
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
    CFrameNormal() : m_x(0), m_y(0), m_z(0) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The texture coordinate's copy constructor, out of line where the budget
// cuts it (0x0043ad50).
struct CFrameTexCoord { // SIZE 0x08, name guessed
    CFrameTexCoord(const CFrameTexCoord& p_other) : m_x(p_other.m_x), m_y(p_other.m_y) {}

    float m_x; // 0x00
    float m_y; // 0x04
};

// The same normal with its zeroing forced into the vertex constructor. name guessed
struct CFrameZeroNormal { // SIZE 0x0c, name guessed
    __forceinline CFrameZeroNormal() : m_x(0), m_y(0), m_z(0) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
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
    return p_box->m_highlighted;
}

// Fills the frame's vertices: the 4 x 4 grid around the text, the text's
// own rectangle, and the highlight bar under the highlighted line (a sliver
// at the left when nothing is highlighted). names guessed
// FUNCTION: GRACHTEN 0x00451050
void CTextBoxControl::UpdateFrame()
{
    if (m_face.m_vertices.m_ptr && m_face.m_material.m_ptr
        && ((MEMaterial*) m_face.m_material.m_ptr)->m_texture.m_ptr) {

        MEVector2 text = GetTextSize(true);                    // name guessed
        MEVector2 size = GetTextSize(true) + m_border * 2.0f; // name guessed
        m_face.m_vertices->Lock(6);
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
                pos.m_y += m_border.m_y;
                break;
            case 2:
                pos.m_y += text.m_y + m_border.m_y;
                break;
            case 3:
                pos.m_y += m_border.m_y * 2.0f + text.m_y;
                break;
            }
            for (int column = 0; column < 4; column++) {
                pos.m_x = size.m_x * -0.5f;
                switch (column) {
                case 0:
                    pos.m_x += 0.0f;
                    break;
                case 1:
                    pos.m_x += m_border.m_x;
                    break;
                case 2:
                    pos.m_x = text.m_x + pos.m_x + m_border.m_x;
                    break;
                case 3:
                    pos.m_x += m_border.m_x * 2.0f + text.m_x;
                    break;
                }
                FrameVertexZero(m_face.m_vertices, n++) =
                    CFrameVertexZero(pos, g_colorWhite, g_frameTexCoords[row * 4 + column]);
            }
        }

        pos = MEVector3(size.m_x * -0.5f, size.m_y * -0.5f, 0.0f);
        FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(m_border.m_x, m_border.m_y, 0.0f) + pos, g_colorWhite, g_middleTexCoords[0]);
        FrameVertexZero(m_face.m_vertices, n++) = CFrameVertexZero(MEVector3(text.m_x + m_border.m_x, m_border.m_y, 0.0f) + pos, g_colorWhite, g_middleTexCoords[1]);
        FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(m_border.m_x, text.m_y + m_border.m_y, 0.0f) + pos, g_colorWhite, g_middleTexCoords[2]);
        FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(text.m_x + m_border.m_x, text.m_y + m_border.m_y, 0.0f) + pos, g_colorWhite, g_middleTexCoords[3]);

        pos = MEVector3(size.m_x * -0.5f, m_highlightY - size.m_y * 0.5f - m_highlightHeight * 0.5f, 0.0f);
        if (HighlightShown(this)) {
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(m_border.m_x, m_border.m_y, 0.0f) + pos, g_colorWhite, g_highlightTexCoords[0]);
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(text.m_x + m_border.m_x, m_border.m_y, 0.0f) + pos, g_colorWhite, g_highlightTexCoords[1]);
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(m_border.m_x, m_highlightHeight + m_border.m_y, 0.0f) + pos, g_colorWhite, g_highlightTexCoords[2]);
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(text.m_x + m_border.m_x, m_highlightHeight + m_border.m_y, 0.0f) + pos, g_colorWhite, g_highlightTexCoords[3]);
        }
        else {
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(0.0f, 0.0f, 0.0f) + pos, g_colorWhite, g_highlightTexCoords[0]);
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(pos - MEVector3(0.1f, 0.0f, 0.0f), g_colorWhite, g_highlightTexCoords[1]);
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(MEVector3(0.0f, 0.0f, 0.0f) + pos, g_colorWhite, g_highlightTexCoords[2]);
            FrameVertex(m_face.m_vertices, n++) = CFrameVertex(pos - MEVector3(0.1f, 0.0f, 0.0f), g_colorWhite, g_highlightTexCoords[3]);
        }
        m_face.m_vertices->Unlock();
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
void CTextBoxControl::PlaceTexts()
{
    if (m_highlighted && m_recolorsHighlight && m_highlight != m_lastHighlight) {
        if (m_lastHighlight >= 0 && m_lastHighlight < m_rows.size()) {
            for (unsigned int j = 0; j < m_columns.size(); j++) {
                METextControl* text = m_cells[j][m_lastHighlight].m_control;
                if (text) {
                    text->SetColors(m_rows[m_lastHighlight].m_topColor, m_rows[m_lastHighlight].m_bottomColor);
                }
            }
        }
        m_lastHighlight = m_highlight;
        if (m_highlight >= 0 && m_highlight < m_rows.size() && m_rows[m_highlight].m_canHighlight) {
            for (unsigned int j = 0; j < m_columns.size(); j++) {
                METextControl* text = m_cells[j][m_highlight].m_control;
                if (text) {
                    text->SetColors(m_highlightColor, m_highlightColor);
                }
            }
        }
    }

    if (m_changed) {
        MEVector2 size = GetTextSize(true) + MEVector2(m_border.m_x * 2.0f, m_border.m_y * 2.0f); // name guessed
        if (m_titleText) {
            MEVector2 offset(GetTextSize(true).m_x * 0.5f, m_lineSpace); // name guessed
            MEVector2 pos = Sum(MEVector2((m_position.m_x) + m_border.m_x, m_border.m_y + m_position.m_y), offset); // name guessed
            m_titleText->SetPosition(pos.m_x - m_position.m_x - size.m_x * 0.5f, pos.m_y - m_position.m_y - size.m_y * 0.5f);
        }
        float indent = 0.0f; // name guessed: centres the texts under a wider title
        if (m_showTitle) {
            float titleWidth = m_titleText ? (m_titleText->m_width) : 0.0f; // name guessed
            float spare = (titleWidth - GetTextSize(false).m_x) * 0.5f; // name guessed
            indent = max(0.0f, spare);
        }
        for (unsigned int i = 0; i < m_rows.size(); i++) {
            unsigned int j = 0; // name guessed
            unsigned long columnOffset = 0; // name guessed
            for (; j < m_columns.size(); j++, columnOffset += sizeof(CTextBoxColumn)) {
                if (ColumnAt(m_cells, columnOffset)[i].m_control) {
                    MEVector2 pos = Sum(MEVector2(indent, 0.0f), GetCellPosition(j, i)); // name guessed
                    switch (ColumnAt(m_columns, columnOffset).m_align) {
                    case 1:
                        pos.m_x += ColumnAt(m_columns, columnOffset).m_width;
                        break;
                    case 2:
                        pos.m_x += ColumnAt(m_columns, columnOffset).m_width * 0.5f;
                        break;
                    }
                    ColumnAt(m_cells, columnOffset)[i].m_position =
                        MEVector3(pos.m_x - m_position.m_x - size.m_x * 0.5f, pos.m_y - m_position.m_y - size.m_y * 0.5f, 0.0f);
                }
            }
        }
    }
}

// METextControl's distance, which the exe folds this with.
float CTextBoxControl::GetDrawDepth()
{
    return -10999.0f;
}
