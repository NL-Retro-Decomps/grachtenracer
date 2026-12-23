// SetArea inlines the texture reference's destructor and Clear, but calls Release.
#pragma inline_depth(2)
#include "engine/mereferencable.h"
#pragma inline_depth()
#include "watercontrol.h"
#include "engine/methreedwords.h"

#include <new.h>
#include "decomp.h"
#include "engine/mevector3.h"
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "engine/mematerial.h"
#include "game.h"
#include "objectlist.h"
#include "level.h"

#include <algorithm>
#include <math.h>

#include <stdlib.h>

DECOMP_SIZE_ASSERT(CWaterCells, 0x90)
DECOMP_SIZE_ASSERT(CWaterNode, 0x1c)
DECOMP_SIZE_ASSERT(CWaterBuffer, 0x1c)
DECOMP_SIZE_ASSERT(CWaterControl, 0x164)

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00521cc0
static MEVector3 g_unk0x521cc0 = MEVector3(0.0f, 0.0f, 0.0f);

// GLOBAL: GRACHTEN 0x00521cb8
static MEColor g_unk0x521cb8 = MEColor(0x00, 0x00, 0x00);

// FUNCTION: GRACHTEN 0x004537a0
CWaterBuffer::~CWaterBuffer()
{
    if (m_data) {
        // Only the deeper cleanup in BuildTree calls the deleting destructor.
#pragma inline_depth(3)
        delete m_data;
#pragma inline_depth()
    }
}

// The water control builds a tree of these blocks (the builder at 0x4569c6
// allocates 0x1c bytes and zeroes the two child pointers). FindBuffer walks
// the tree with two grid coordinates: a coordinate above 7 belongs to a child
// block, so the function lowers it by 8 and descends. The callers in
// 0x00457c60 sample the water height around a position with this.
#pragma auto_inline(off) // the height query (0x00457c60) calls it
// FUNCTION: GRACHTEN 0x004537b0
CWaterBuffer* CWaterBuffer::FindBuffer(int* p_x, int* p_y)
{
    CWaterBuffer* p_result = this;
    if (*p_x >= 8) {
        *p_x -= 8;
        p_result = p_result->m_neighbours[1];
        if (p_result == NULL) {
            return NULL;
        }
    }
    if (*p_y >= 8) {
        *p_y -= 8;
        p_result = p_result->m_neighbours[3];
    }
    return p_result;
}
#pragma auto_inline(on)

// Gives every water cell of both generations a random height from
// -p_strength to p_strength - 1, then lets the ripples run two steps.
// name guessed
// FUNCTION: GRACHTEN 0x004537f0
void CWaterBuffer::Stir(int p_strength)
{
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            int height; // name guessed
            if ((m_unk0x14[y] >> x) & 1) {
                height = rand() % (p_strength * 2) - p_strength;
            }
            else {
                height = 0;
            }
            m_data->Previous()[y][x] = height;
            m_data->Current()[y][x] = height;
        }
    }
    for (int i = 0; i < 2; i++) {
        Update();
        m_data->m_current = 1 - m_data->m_current;
    }
}

// A block's cells next to a missing neighbour read as calm water. name guessed
// GLOBAL: GRACHTEN 0x00521ccc
signed char g_calmCells[64];

// Indexed with -128 to 127: the next height for a value. The control at
// 0x00455750 fills it. name guessed
// GLOBAL: GRACHTEN 0x00521d0c
signed char g_waterDamping[256];

// name guessed
static inline signed char* PreviousCells(CWaterBuffer* p_buffer)
{
    return p_buffer && p_buffer->m_data ? p_buffer->m_data->Previous()[0] : g_calmCells;
}

// name guessed
static inline void Ripple(signed char* p_cell, int p_sum)
{
    int value = (p_sum >> 2) - *p_cell;
    if (value < -128) {
        value = -128;
    }
    else if (value > 127) {
        value = 127;
    }
    *p_cell = g_waterDamping[value + 128];
}

// Prefer the corner reached through the horizontal neighbour. If that path
// is missing, try the same corner through the vertical one. Names guessed.
static inline CWaterBuffer* LeftCorner(CWaterBuffer* p_vertical, CWaterBuffer* p_first)
{
    CWaterBuffer* result = p_first; // name guessed
    if (!result && p_vertical) {
        result = p_vertical->m_neighbours[0];
    }
    return result;
}

// Names guessed.
static inline CWaterBuffer* RightCorner(CWaterBuffer* p_vertical, CWaterBuffer* p_first)
{
    CWaterBuffer* result = p_first; // name guessed
    if (!result && p_vertical) {
        result = p_vertical->m_neighbours[1];
    }
    return result;
}

// One step of the ripples: every water cell becomes the average of its eight
// neighbours in the other generation minus its own height, damped through
// the table. The edges read the neighbouring blocks.
// FUNCTION: GRACHTEN 0x00453890
void CWaterBuffer::Update()
{
    CWaterBuffer* left = m_neighbours[0];
    CWaterBuffer* right = m_neighbours[1];
    CWaterBuffer* up = m_neighbours[2];
    CWaterBuffer* down = m_neighbours[3];

    CWaterBuffer* upLeft = LeftCorner(up, left ? left->m_neighbours[2] : NULL); // name guessed
    CWaterBuffer* downLeft = LeftCorner(down, left ? left->m_neighbours[3] : NULL); // name guessed
    CWaterBuffer* upRight = RightCorner(up, right ? right->m_neighbours[2] : NULL); // name guessed
    CWaterBuffer* downRight = RightCorner(down, right ? right->m_neighbours[3] : NULL); // name guessed

    signed char* cur = m_data->Current()[0];
    signed char* prev = m_data->Previous()[0];
    signed char* l = PreviousCells(left);
    signed char* r = PreviousCells(right);
    signed char* u = PreviousCells(up);
    signed char* d = PreviousCells(down);
    signed char* ul = PreviousCells(upLeft);
    signed char* dl = PreviousCells(downLeft);
    signed char* ur = PreviousCells(upRight);
    signed char* dr = PreviousCells(downRight);
    int x;

    // Start at the edge next to this block.
    l += 7;
    u += 56;
    dl += 7;
    ur += 56;

    if (m_unk0x14[0] & 1) {
        Ripple(cur, ul[63] + prev[9] + u[0] + prev[8] + u[1] + l[8] + l[0] + prev[1]);
    }
    cur++;
    prev++;
    l += 8;
    u++;
    for (x = 1; x < 7; x++, cur++, prev++, u++) {
        if ((m_unk0x14[0] >> x) & 1) {
            Ripple(cur, u[-1] + prev[9] + u[0] + prev[8] + u[1] + prev[7] + prev[-1] + prev[1]);
        }
    }
    if (m_unk0x14[0] & 0x80) {
        Ripple(cur, u[-1] + r[8] + u[0] + prev[8] + ur[0] + prev[7] + prev[-1] + r[0]);
    }
    cur++;
    prev++;
    r += 8;

    for (int y = 1; y < 7; y++) {
        if (m_unk0x14[y] & 1) {
            Ripple(cur, l[-8] + prev[9] + prev[-8] + prev[8] + prev[-7] + l[8] + l[0] + prev[1]);
        }
        cur++;
        prev++;
        l += 8;
        for (x = 1; x < 7; x++, cur++, prev++) {
            if ((m_unk0x14[y] >> x) & 1) {
                Ripple(cur, prev[-9] + prev[9] + prev[-8] + prev[8] + prev[-7] + prev[7] + prev[-1] + prev[1]);
            }
        }
        if (m_unk0x14[y] & 0x80) {
            Ripple(cur, prev[-9] + r[8] + prev[-8] + prev[8] + r[-8] + prev[7] + prev[-1] + r[0]);
        }
        cur++;
        prev++;
        r += 8;
    }

    if (m_unk0x14[7] & 1) {
        Ripple(cur, l[-8] + d[1] + prev[-8] + d[0] + prev[-7] + dl[0] + l[0] + prev[1]);
    }
    cur++;
    prev++;
    d++;
    for (x = 1; x < 7; x++, cur++, prev++, d++) {
        if ((m_unk0x14[7] >> x) & 1) {
            Ripple(cur, prev[-9] + d[1] + prev[-8] + d[0] + prev[-7] + d[-1] + prev[-1] + prev[1]);
        }
    }
    if (m_unk0x14[7] & 0x80) {
        Ripple(cur, prev[-9] + dr[0] + prev[-8] + d[0] + r[-8] + d[-1] + prev[-1] + r[0]);
    }
}

// Frees the node's records, and when the first link is 0xffff the water
// buffer behind it. name guessed
// FUNCTION: GRACHTEN 0x00453e60
void CWaterNode::FreeTree()
{
    for (int i = 0; i < 4; i++) {
        CWaterNode* record = FindRecord(i); // name guessed
        if (record != NULL) {
            record->FreeTree();
        }
    }
    if (m_unk0x14[0] == 0xffff) {
        CWaterBuffer* buffer = *(CWaterBuffer**) &m_unk0x14[1]; // name guessed
        if (buffer != NULL) {
            delete buffer;
        }
    }
}

// The block at cell p_x, p_y below this one, which covers p_size cells
// along each side, or NULL when the tree has none there. The records go
// as BuildTree (0x00456740) makes them: right, this corner, below, and
// right below. names guessed
// FUNCTION: GRACHTEN 0x00453ed0
CWaterNode* CWaterNode::Find(int p_size, int p_x, int p_y)
{
    if (m_unk0x14[0] == 0xffff && *(CWaterBuffer**) &m_unk0x14[1] != NULL) {
        if (m_x == p_x && m_y == p_y) {
            return this;
        }
        return NULL;
    }

    int half = p_size / 2; // name guessed
    if (p_x >= m_x + half) {
        if (p_y >= m_y + half) {
            return FindBelow(3, half, p_x, p_y);
        }
        return FindBelow(0, half, p_x, p_y);
    }
    if (p_y >= m_y + half) {
        return FindBelow(2, half, p_x, p_y);
    }
    return FindBelow(1, half, p_x, p_y);
}

// Adds the vertices and indices the block's water surface needs to the two
// counters: its own grid and the seams to the right and lower blocks. The
// block's buffer hangs at 0x16 when the first link is 0xffff. names guessed
// FUNCTION: GRACHTEN 0x00454000
void CWaterNode::CountVertices(int* p_vertices, int* p_indices)
{
    CWaterBuffer* buffer = m_unk0x14[0] == 0xffff ? *(CWaterBuffer**) &m_unk0x14[1] : NULL; // name guessed
    CWaterBuffer* rightBuffer = buffer->m_neighbours[1]; // name guessed
    CWaterBuffer* lowerBuffer = buffer->m_neighbours[3]; // name guessed
    CWaterCells* cells = buffer->m_data;           // name guessed
    CWaterCells* right = rightBuffer ? rightBuffer->m_data : NULL; // name guessed
    CWaterCells* lower = lowerBuffer ? lowerBuffer->m_data : NULL; // name guessed
    int width = cells ? cells->m_unk0x04 : 1;           // name guessed
    int height = cells ? cells->m_unk0x08 : 1;          // name guessed
    int rightHeight = right ? right->m_unk0x08 : 1;     // name guessed
    int lowerWidth = lower ? lower->m_unk0x04 : 1;      // name guessed
    *p_vertices += width * height;
    *p_indices += (width - 1) * (height - 1) * 6;
    *p_vertices += rightHeight + 1;
    *p_indices += (height + rightHeight - 1) * 3;
    *p_vertices += lowerWidth;
    *p_indices += (lowerWidth + width - 1) * 3;
}

// A cell's height between its two generations, p_phase out of 256 of the
// way from the previous one to the current one. name guessed
static inline signed char BlendCell(signed char p_previous, signed char p_current, int p_phase)
{
    return (p_previous * (256 - p_phase) + p_current * p_phase) >> 8;
}

// One vertex of the water at grid point p_x, p_z with height p_height: the
// normal comes from the heights to the right and below, the texture
// coordinates from the eye reflected on it (an environment map), and the
// colour from how much of the sun it reflects towards the eye. names guessed
static inline void SetWaterVertex(CWaterControl* p_control, int p_right, int p_below, int p_height, int p_z, int p_x, MEVertex* p_vertex)
{
    float scaleX = p_control->m_matrix.m_unk0x00[0]; // name guessed
    float scaleY = p_control->m_matrix.m_unk0x00[5]; // name guessed
    float scaleZ = p_control->m_matrix.m_unk0x00[10]; // name guessed
    float worldY = p_height * scaleY; // name guessed
    p_vertex->m_position = MEVector3(p_x * scaleX, worldY, p_z * scaleZ) + p_control->m_matrix.GetPosition();

    MEVector3 toEye = g_unk0x522e6c->GetCameraPosition() - p_vertex->m_position; // name guessed
    float length = sqrt(toEye.LengthSquared()); // name guessed
    toEye.Scale(1.0f / length);

    MEVector3 normal( // name guessed
        -((p_height - p_right) * scaleZ * scaleY),
        scaleZ * scaleX,
        -((p_height - p_below) * scaleX * scaleY)
    );
    length = sqrt(normal.LengthSquared());
    normal.Scale(1.0f / length);

    MEVector3 reflected = (normal.Dot(toEye) * 2) * normal - toEye; // name guessed
    p_vertex->m_texCoord[0] = reflected.m_x;
    p_vertex->m_texCoord[1] = reflected.m_z;

    float sun = normal.Dot(g_unk0x521cc0); // name guessed
    float fade = sun < 0.5f ? 1.0f : (1.0f - sun) * 2; // name guessed
    MEVector3 glare = (sun * 2) * normal - g_unk0x521cc0; // name guessed
    float shine = glare.Dot(toEye) * fade; // name guessed
    if (shine > 0.0f) {
        p_vertex->m_color = g_unk0x521cb8.Scaled((shine + 1.0f) * 0.5f);
    }
    else {
        p_vertex->m_color = g_unk0x521cb8.Scaled(0.5f);
    }
}

// The same for the block's own grid; only the grouping of the normal's z
// differs. That there were two helpers is a guess: the exe multiplies that z
// by scaleX before scaleY here and the other way round in the three seam
// expansions, and in every form tried VC6 gave all expansions of one helper
// the same order. name guessed
static inline void SetGridVertex(CWaterControl* p_control, int p_right, int p_below, int p_height, int p_z, int p_x, MEVertex* p_vertex)
{
    float scaleX = p_control->m_matrix.m_unk0x00[0]; // name guessed
    float scaleY = p_control->m_matrix.m_unk0x00[5]; // name guessed
    float scaleZ = p_control->m_matrix.m_unk0x00[10]; // name guessed
    float worldY = p_height * scaleY; // name guessed
    p_vertex->m_position = MEVector3(p_x * scaleX, worldY, p_z * scaleZ) + p_control->m_matrix.GetPosition();

    MEVector3 toEye = g_unk0x522e6c->GetCameraPosition() - p_vertex->m_position; // name guessed
    float length = sqrt(toEye.LengthSquared()); // name guessed
    toEye.Scale(1.0f / length);

    MEVector3 normal( // name guessed
        -((p_height - p_right) * scaleZ * scaleY),
        scaleZ * scaleX,
        -(((p_height - p_below) * scaleX) * scaleY)
    );
    length = sqrt(normal.LengthSquared());
    normal.Scale(1.0f / length);

    MEVector3 reflected = (normal.Dot(toEye) * 2) * normal - toEye; // name guessed
    p_vertex->m_texCoord[0] = reflected.m_x;
    p_vertex->m_texCoord[1] = reflected.m_z;

    float sun = normal.Dot(g_unk0x521cc0); // name guessed
    float fade = sun < 0.5f ? 1.0f : (1.0f - sun) * 2; // name guessed
    MEVector3 glare = (sun * 2) * normal - g_unk0x521cc0; // name guessed
    float shine = glare.Dot(toEye) * fade; // name guessed
    if (shine > 0.0f) {
        p_vertex->m_color = g_unk0x521cb8.Scaled((shine + 1.0f) * 0.5f);
    }
    else {
        p_vertex->m_color = g_unk0x521cb8.Scaled(0.5f);
    }
}

// Blends the block's heights and those along the right and lower edges into
// one grid, then writes the block's vertices and triangles and the seams to
// the right and lower blocks, which may use a coarser step. names guessed
// The exe expands SetGridVertex once and SetWaterVertex three times but calls
// every vector function inside them except the position's constructor and
// GetPosition (whose own constructor is a call): VC6's inline budget. Cell,
// IndexAt and the bool chains in the seams keep the share of all four sites
// in that window; the msvc6t plan of this file shows it.
// FUNCTION: GRACHTEN 0x004540f0
void CWaterNode::BuildMesh(CWaterControl* p_control, MEVertexBuffer* p_vertices, int p_firstVertex, int* p_vertex, MEVertexIndexBuffer* p_indices, int* p_index, int p_phase)
{
    CWaterBuffer* buffer = m_unk0x14[0] == 0xffff ? *(CWaterBuffer**) &m_unk0x14[1] : NULL; // name guessed
    CWaterBuffer* rightBuffer = buffer->m_neighbours[1]; // name guessed
    CWaterBuffer* lowerBuffer = buffer->m_neighbours[3]; // name guessed
    CWaterBuffer* cornerBuffer = RightCorner(lowerBuffer, rightBuffer ? rightBuffer->m_neighbours[3] : NULL); // name guessed
    CWaterCells* cells = buffer->m_data;                                 // name guessed
    CWaterCells* right = rightBuffer ? rightBuffer->m_data : NULL;       // name guessed
    CWaterCells* lower = lowerBuffer ? lowerBuffer->m_data : NULL;       // name guessed
    CWaterCells* corner = cornerBuffer ? cornerBuffer->m_data : NULL;    // name guessed
    int width = cells ? cells->m_unk0x04 : 1;           // name guessed
    int stepX = 8 / width;                              // name guessed
    int height = cells ? cells->m_unk0x08 : 1;          // name guessed
    int stepY = 8 / height;                             // name guessed
    int rightHeight = right ? right->m_unk0x08 : 1;     // name guessed
    int rightStep = 8 / rightHeight;                    // name guessed
    int lowerWidth = lower ? lower->m_unk0x04 : 1;      // name guessed
    int lowerStep = 8 / lowerWidth;                     // name guessed

    // The heights of this block and one row and column of its neighbours.
    signed char heights[16][16]; // name guessed
    memset(heights, 0, sizeof(heights));
    int x; // name guessed
    int y; // name guessed
    if (cells) {
        for (y = 0; y < 8; y++) {
            for (x = 0; x < 8; x++) {
                heights[y][x] = BlendCell(cells->Cell(1, x, y), cells->Cell(0, x, y), p_phase);
            }
        }
    }
    if (right) {
        for (y = 0; y < 8; y++) {
            heights[y][8] = BlendCell(right->Cell(1, 0, y), right->Cell(0, 0, y), p_phase);
        }
        for (y = 0; y < 8; y += rightStep) {
            heights[y][9] = BlendCell(right->Cell(1, 1, y), right->Cell(0, 1, y), p_phase);
        }
    }
    if (lower) {
        for (x = 0; x < 8; x++) {
            heights[8][x] = BlendCell(lower->Cell(1, x, 0), lower->Cell(0, x, 0), p_phase);
        }
        for (x = 0; x < 8; x += lowerStep) {
            heights[9][x] = BlendCell(lower->Cell(1, x, 1), lower->Cell(0, x, 1), p_phase);
        }
    }
    if (corner) {
        heights[8][8] = BlendCell(corner->Cell(1, 0, 0), corner->Cell(0, 0, 0), p_phase);
        heights[8][9] = BlendCell(corner->Cell(1, 1, 0), corner->Cell(0, 1, 0), p_phase);
        heights[9][8] = BlendCell(corner->Cell(1, 0, 1), corner->Cell(0, 0, 1), p_phase);
    }

    // The block's own grid.
    int index; // name guessed
    int first = *p_vertex - p_firstVertex; // name guessed
    for (y = 0; y < 8; y += stepY) {
        for (x = 0; x < 8; x += stepX) {
            index = (*p_vertex)++;
            SetGridVertex(p_control, heights[y][x + 1], heights[y + 1][x], heights[y][x], m_y + y, m_x + x, &p_vertices->m_vertices[index]);
        }
    }
    for (y = 0; y < height - 1; y++) {
        for (x = 0; x < width - 1; x++) {
            p_indices->IndexAt((*p_index)++) = y * width + first + x;
            p_indices->IndexAt((*p_index)++) = (y + 1) * width + first + x;
            p_indices->IndexAt((*p_index)++) = (y + 1) * width + first + x + 1;
            p_indices->IndexAt((*p_index)++) = y * width + first + x;
            p_indices->IndexAt((*p_index)++) = (y + 1) * width + first + x + 1;
            p_indices->IndexAt((*p_index)++) = y * width + first + x + 1;
        }
    }

    // The corner the right and lower seams share.
    int cornerVertex = *p_vertex - p_firstVertex; // name guessed
    index = (*p_vertex)++;
    SetWaterVertex(p_control, heights[8][9], heights[9][8], heights[8][8], m_y + 8, m_x + 8, &p_vertices->m_vertices[index]);

    // The seam to the right block: its left column at the right neighbour's
    // step, stitched to this block's right column.
    int rightFirst = *p_vertex - p_firstVertex; // name guessed
    for (y = 0; y < 8; y += rightStep) {
        index = (*p_vertex)++;
        SetWaterVertex(p_control, heights[y][9], heights[y + 1][8], heights[y][8], m_y + y, m_x + 8, &p_vertices->m_vertices[index]);
    }
    int own = 0;             // name guessed
    int other = 0;           // name guessed
    int i; // name guessed
    for (i = 0; i < height + rightHeight - 1; i++) {
        bool ownSide; // name guessed: step along this block's column
        if (own == height - 1) {
            ownSide = false;
        }
        else if (other == rightHeight) {
            ownSide = true;
        }
        else {
            ownSide = (own * 2 + 1) * stepY < (other * 2 + 1) * rightStep;
        }
        if (ownSide) {
            p_indices->IndexAt((*p_index)++) = (own + 1) * width + first - 1;
            p_indices->IndexAt((*p_index)++) = (own + 2) * width + first - 1;
            p_indices->IndexAt((*p_index)++) = other == rightHeight ? cornerVertex : rightFirst + other;
            own++;
        }
        else {
            p_indices->IndexAt((*p_index)++) = (own + 1) * width + first - 1;
            p_indices->IndexAt((*p_index)++) = other + 1 == rightHeight ? cornerVertex : rightFirst + other + 1;
            p_indices->IndexAt((*p_index)++) = rightFirst + other;
            other++;
        }
    }

    // The seam to the lower block, the same way along the bottom row.
    int lowerFirst = *p_vertex - p_firstVertex; // name guessed
    for (x = 0; x < 8; x += lowerStep) {
        index = (*p_vertex)++;
        SetWaterVertex(p_control, heights[8][x + 1], heights[9][x], heights[8][x], m_y + 8, m_x + x, &p_vertices->m_vertices[index]);
    }
    int lowerOwn = 0;   // name guessed
    int lowerOther = 0; // name guessed
    for (i = 0; i < lowerWidth + width - 1; i++) {
        bool ownSide; // name guessed
        if (lowerOwn == width - 1) {
            ownSide = false;
        }
        else if (lowerOther == lowerWidth) {
            ownSide = true;
        }
        else {
            ownSide = (lowerOwn * 2 + 1) * stepX < (lowerOther * 2 + 1) * lowerStep;
        }
        if (ownSide) {
            p_indices->IndexAt((*p_index)++) = lowerOther == lowerWidth ? cornerVertex : lowerFirst + lowerOther;
            p_indices->IndexAt((*p_index)++) = (height - 1) * width + first + lowerOwn + 1;
            p_indices->IndexAt((*p_index)++) = (height - 1) * width + first + lowerOwn;
            lowerOwn++;
        }
        else {
            p_indices->IndexAt((*p_index)++) = lowerFirst + lowerOther;
            p_indices->IndexAt((*p_index)++) = lowerOther + 1 == lowerWidth ? cornerVertex : lowerFirst + lowerOther + 1;
            p_indices->IndexAt((*p_index)++) = (height - 1) * width + lowerOwn + first;
            lowerOther++;
        }
    }
}


// FUNCTION: GRACHTEN 0x004553e0
CWaterControl::CWaterControl() :
    m_unk0xa0(0), m_unk0xa4(0), m_unk0xa8(0), m_unk0xac(0.0f), m_unk0xb0(0), m_unk0xb4(0),
    m_unk0xb8(0), m_unk0xbc(0.0f), m_unk0xc0(0), m_unk0x124(NULL), m_unk0x128(0),
    m_unk0x15c(0.0f), m_unk0x160(0.0f)
{
}

// FUNCTION: GRACHTEN 0x004554f0
CString CWaterControl::GetName()
{
    return "CWaterControl";
}

// FUNCTION: GRACHTEN 0x00455520
float CWaterControl::VTable0x1c()
{
    return 10000.0f;
}

// 100%: frees the first block's records and buffer, then the blocks. The
// qualified destructor call and operator delete keep the buffer destructor
// out of line only here; FreeNode keeps its inlined copy. The record lookup
// reads like FreeNode's (0x004556d0) with its second Record call cut by the
// budget, which the linker folds with FindRecord. name guessed
// FUNCTION: GRACHTEN 0x00455550
CWaterControl::~CWaterControl()
{
    CWaterNode* node = m_unk0x124; // name guessed
    if (node != NULL) {
        for (int i = 0; i < 4; i++) {
            if (node->Record(i) != NULL) {
#pragma inline_depth(0) // out of line in the original
                node->FindRecord(i)->FreeNode(0);
#pragma inline_depth()
            }
        }
        if (node->m_unk0x14[0] == 0xffff) {
            CWaterBuffer* buffer = *(CWaterBuffer**) &node->m_unk0x14[1]; // name guessed
            if (buffer != NULL) {
#pragma inline_depth(0) // the buffer destructor is out of line in the original
                buffer->CWaterBuffer::~CWaterBuffer();
                operator delete(buffer);
#pragma inline_depth()
            }
        }
    }
    delete m_unk0x124;
}

// The record a link points to: the block's records sit behind the links at
// 28 bytes each, and the first link is 0xffff when the block has none.
// FUNCTION: GRACHTEN 0x004556a0
CWaterNode* CWaterNode::FindRecord(int p_index)
{
    return Record(p_index);
}

// Frees the node's records and, when the first link is 0xffff, the water
// buffer behind them, deletes the node itself when p_flag has bit 0, and
// returns the node. The three callers in the exe all pass 0 and ignore the
// result. name guessed
// FUNCTION: GRACHTEN 0x004556d0
CWaterNode* CWaterNode::FreeNode(int p_flag)
{
    for (int i = 0; i < 4; i++) {
        CWaterNode* record = FindRecord(i); // name guessed
        if (record != NULL) {
            record->FreeNode(0);
        }
    }
    if (m_unk0x14[0] == 0xffff) {
        CWaterBuffer* buffer = *(CWaterBuffer**) &m_unk0x14[1]; // name guessed
        if (buffer != NULL) {
            delete buffer;
        }
    }
    if (p_flag & 1) {
        delete this;
    }
    return this;
}

// Sets the water quality: the grid size and three settings per level, then
// the same damping table FUN_00455890 fills. name guessed
// FUNCTION: GRACHTEN 0x00455750
void CWaterControl::SetQuality(int p_level)
{
    switch (p_level) {
    case 0:
        m_unk0xa0 = 512;
        m_unk0xa4 = 50;
        m_unk0xa8 = 20;
        m_unk0xac = 0.05f;
        break;
    case 1:
        m_unk0xa0 = 1024;
        m_unk0xa4 = 100;
        m_unk0xa8 = 30;
        m_unk0xac = 0.03f;
        break;
    case 2:
        m_unk0xa0 = 2048;
        m_unk0xa4 = 200;
        m_unk0xa8 = 60;
        m_unk0xac = 0.02f;
        break;
    }
    m_unk0xb0 = 3.5f;
    m_unk0xb4 = 9.0f;
    m_unk0xb8 = 8;
    m_unk0xbc = 0.95f;
    m_unk0xc0 = 32;
    int value; // name guessed
    for (int i = -128; i <= 0; i++) {
        if (i > -m_unk0xc0) {
            value = i;
        }
        else {
            value = (signed char)(i * m_unk0xbc - 0.5f);
        }
        g_waterDamping[i + 128] = value;
    }
    for (i = 0; i <= 127; i++) {
        if (i < m_unk0xc0) {
            value = i;
        }
        else {
            value = (signed char)(i * m_unk0xbc + 0.5f);
        }
        g_waterDamping[i + 128] = value;
    }
}

// Fills the damping table from the two quality settings: below -m_unk0xc0 and
// above it the value is the height times m_unk0xbc rounded, in between the
// height itself. Nothing in the exe calls it; 0x00455750 keeps the same two
// loops at its end. names guessed
// FUNCTION: GRACHTEN 0x00455890
void CWaterControl::FUN_00455890()
{
    int value; // name guessed
    for (int i = -128; i <= 0; i++) {
        if (i > -m_unk0xc0) {
            value = i;
        }
        else {
            value = (signed char)(i * m_unk0xbc - 0.5f);
        }
        g_waterDamping[i + 128] = value;
    }
    for (i = 0; i <= 127; i++) {
        if (i < m_unk0xc0) {
            value = i;
        }
        else {
            value = (signed char)(i * m_unk0xbc + 0.5f);
        }
        g_waterDamping[i + 128] = value;
    }
}

// Sets the area from the two corners and clears the cells. name guessed
// FUNCTION: GRACHTEN 0x004561a0
void CWaterControl::FUN_004561a0(const MEVector2& p_min, const MEVector2& p_max)
{
    SetArea(p_min, p_max);
    SetCells(NULL);
}

// Puts p_texture on the face; the old reference goes through the
// out-of-line MEReferencable::ReleaseCount (0x00404530). name guessed
static inline void SetFaceTexture(MEFace& p_face, const MERefPtr<MEReferencable>& p_texture)
{
    MERefPtr<MEModelPartUnk0x10>& texture = p_face.m_unk0x04; // name guessed
    if (texture.m_ptr != (MEModelPartUnk0x10*) p_texture.m_ptr) {
        if (texture.m_ptr) {
            texture.m_ptr->ReleaseCount();
            texture.m_ptr = NULL;
        }
        texture.m_ptr = (MEModelPartUnk0x10*) p_texture.m_ptr;
        if (texture.m_ptr) {
            texture.m_ptr->AddRef();
        }
    }
}

#pragma auto_inline(off) // FUN_004561a0 calls it out of line
// Puts the water over the rectangle p_min to p_max: the cloud texture for
// the face, the ripple step from the grid size and the shorter side, and a
// matrix that maps the grid's cells onto the rectangle (its inverse at
// 0xf4). names guessed
// FUNCTION: GRACHTEN 0x004561d0
void CWaterControl::SetArea(const MEVector2& p_min, const MEVector2& p_max)
{
    MEMaterial material; // name guessed
    material.m_unk0x20 = "cloud2.bmp";
    SetFaceTexture(m_face, MELoadTexture(material));

    float width = p_max.m_x - p_min.m_x;  // name guessed
    float height = p_max.m_y - p_min.m_y; // name guessed
    float side = width < height ? width : height; // name guessed
    m_unk0x160 = 1.0f / (m_unk0xa0 * m_unk0xb4 / side);

    METransform transform; // name guessed
    int intervals = m_unk0xa0 - 1; // name guessed
    transform.m_unk0x00[3] = p_min.m_x;
    transform.m_unk0x00[11] = p_min.m_y;
    transform.m_unk0x00[0] = (p_max.m_x - p_min.m_x) / intervals;
    transform.m_unk0x00[5] = m_unk0xb0 * (1.0f / 127.0f);
    transform.m_unk0x00[10] = (p_max.m_y - p_min.m_y) / intervals;
    m_matrix = transform;
    transform.FUN_0046a9b0();
    m_unk0xf4 = transform;
}

// The water buffer behind a block's links. name guessed
static inline CWaterBuffer* BufferOf(CWaterNode* p_node)
{
    return p_node->m_unk0x14[0] == 0xffff ? *(CWaterBuffer**) &p_node->m_unk0x14[1] : NULL;
}

// The buffer of the block at p_x, p_y, if there is one. names guessed
static inline CWaterBuffer* BufferAt(CWaterControl* p_water, int p_x, int p_y)
{
    CWaterNode* tree = p_water->m_unk0x124; // name guessed
    CWaterNode* found = tree->Find(p_water->m_unk0xa0, p_x, p_y); // name guessed
    return found ? BufferOf(found) : NULL;
}

// Gives the buffer of p_node its grid of heights. names guessed
static inline void GiveCells(CWaterNode* p_node, CWaterCells* p_cells)
{
    BufferOf(p_node)->m_data = p_cells;
}

// Builds the tree of blocks from the cells' bits, then links each block's
// buffer to its four neighbours and gives the first m_unk0xa4 blocks their
// grids of heights. names guessed
// BufferAt and GiveCells keep the calls to _Ucopy and _Ufill in the
// second push_back.
// FUNCTION: GRACHTEN 0x00456360
void CWaterControl::SetCells(unsigned char* p_bits)
{
    int blocks = m_unk0xa0 / 8; // name guessed
    m_unk0x124 = (CWaterNode*) operator new((int) (blocks * blocks * 1.4f) * sizeof(CWaterNode));
    BuildTree(p_bits, 0, 0, m_unk0xa0);

    // Down to the blocks the tree has. name guessed
    CWaterNode* nodes = (CWaterNode*) operator new(m_unk0x128 * sizeof(CWaterNode));
    memcpy(nodes, m_unk0x124, m_unk0x128 * sizeof(CWaterNode));
    operator delete(m_unk0x124);
    m_unk0x124 = nodes;

    int i; // name guessed
    for (i = 0; i < m_unk0x128; i++) {
        if (m_unk0x124[i].m_unk0x14[0] == 0xffff && *(CWaterBuffer**) &m_unk0x124[i].m_unk0x14[1] != NULL) {
            m_unk0x12c.push_back(&m_unk0x124[i]);
        }
    }

    // Left, right, up and down, in the order of the buffer's neighbours.
    int steps[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; // name guessed
    for (i = 0; i < m_unk0x12c.size(); i++) {
        CWaterNode* node = m_unk0x12c[i]; // name guessed
        for (int k = 0; k < 4; k++) {
            CWaterBuffer* neighbour = BufferAt(this, node->m_x + steps[k][0] * 8, node->m_y + steps[k][1] * 8); // name guessed
            BufferOf(node)->m_neighbours[k] = neighbour;
        }
    }

    for (i = 0; i < m_unk0xa4 && i < m_unk0x12c.size(); i++) {
        GiveCells(m_unk0x12c[i], new CWaterCells);
        m_unk0x14c.push_back(m_unk0x12c[i]);
    }
}
#pragma auto_inline(on)

// The record's sphere is worked out with the vector constructor (0x00413490,
// engine/methreedwords.h) and the member operator* out of line. names guessed
static inline CThreeDwords ScaledBy(const MEVector3& p_vector, float p_scale)
{
    return CThreeDwords(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

#pragma inline_depth(0)
static inline void FreeTreeOf(CWaterNode* p_node)
{
    p_node->FreeTree();
}

static inline MEVector3 Times(const MEVector3& p_vector, float p_scale)
{
    return p_vector * p_scale;
}
#pragma inline_depth()

// One row of 8 cells from the bits: all water without bits, none outside
// the grid. name guessed
static inline unsigned char RowAt(int p_side, unsigned char* p_bits, int p_x, int p_y)
{
    if (!p_bits) {
        return 0xff;
    }
    if (p_x >= 0 && p_x < p_side && p_y >= 0 && p_y < p_side) {
        return p_bits[(p_y * p_side + p_x) / 8];
    }
    return 0;
}

// The links of a record are the numbers of its children counted from its
// own. name guessed
static inline unsigned short LinkTo(int p_child, int p_index)
{
    return p_child ? p_child - p_index : 0;
}

// FUNCTION: GRACHTEN 0x00456740
int CWaterControl::BuildTree(unsigned char* p_bits, int p_x, int p_y, int p_size)
{
    CWaterNode* node = new (&m_unk0x124[m_unk0x128]) CWaterNode; // name guessed
    int index = m_unk0x128++; // name guessed
    node->m_x = p_x;
    node->m_y = p_y;
    MEVector3 low = m_matrix.TransformPoint(MEVector3(p_x, -128.0f, p_y)); // name guessed
    MEVector3 high = m_matrix.TransformPoint(MEVector3(p_x + p_size, 127.0f, p_y + p_size)); // name guessed
    node->m_center = (const MEVector3&) ScaledBy(high + low, 0.5f);
    node->m_radius = Times(high - low, 0.5f).Length();

    if (p_size > 8) {
        int half = p_size / 2; // name guessed
        int a = BuildTree(p_bits, p_x + half, p_y, half); // name guessed
        int b = BuildTree(p_bits, p_x, p_y, half);        // name guessed
        int c = BuildTree(p_bits, p_x, p_y + half, half); // name guessed
        int d = BuildTree(p_bits, p_x + half, p_y + half, half); // name guessed
        unsigned short* links = node->m_unk0x14; // name guessed
        links[0] = LinkTo(a, index);
        links[1] = LinkTo(b, index);
        links[2] = LinkTo(c, index);
        links[3] = LinkTo(d, index);
        bool leaf = node->m_unk0x14[0] == 0xffff
            || (node->m_unk0x14[0] == 0 && node->m_unk0x14[1] == 0 && node->m_unk0x14[2] == 0
                && node->m_unk0x14[3] == 0); // name guessed
        if (leaf) {
            FreeTreeOf(node);
            m_unk0x128--;
            return 0;
        }
        return index;
    }

    // A block of 8 by 8 cells: one byte of bits per row. Without bits it is
    // all water.
    CWaterBuffer* buffer = new CWaterBuffer; // name guessed
    node->m_unk0x14[0] = 0xffff;
    *(CWaterBuffer**) &node->m_unk0x14[1] = buffer;
    bool empty = true; // name guessed
    for (int i = 0; i < 8; i++) {
        unsigned char row = RowAt(m_unk0xa0, p_bits, p_x, p_y + i); // name guessed
        buffer->m_unk0x14[i] = row;
        if (row) {
            empty = false;
        }
    }
    if (empty) {
        node->FreeNode(0);
        m_unk0x128--;
        return 0;
    }
    return index;
}

bool IsOlder(CWaterNode* p_a, CWaterNode* p_b); // name guessed
bool IsNearer(CWaterNode* p_a, CWaterNode* p_b);

// Nearest first, back and forth (a cocktail sort). name guessed
static inline void SortNearestFirst(std::vector<CWaterNode*>& p_nodes)
{
    if (p_nodes.end() - p_nodes.begin() > 1) {
        CWaterNode** last = p_nodes.end() - 1; // name guessed
        CWaterNode** low = p_nodes.begin();    // name guessed
        CWaterNode** high = p_nodes.end() - 1; // name guessed
        while (low < high) {
            CWaterNode** swapped = NULL; // name guessed
            CWaterNode** p;              // name guessed
            for (p = low; p < high; p++) {
                if (IsNearer(p[1], p[0])) {
                    std::swap(p[0], p[1]);
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                if (IsNearer(p[0], p[-1])) {
                    std::swap(p[-1], p[0]);
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
}

// Oldest grids first. As in SortByPoints, start with the low end of the range. Names guessed.
static inline void SortOldestFirst(CWaterNode** p_first, CWaterNode** p_end)
{
    if (p_end - p_first > 1) {
        CWaterNode** low = p_first;    // name guessed
        CWaterNode** last = p_end - 1; // name guessed
        CWaterNode** high = p_end - 1; // name guessed
        while (low < high) {
            CWaterNode** swapped = NULL; // name guessed
            CWaterNode** p;              // name guessed
            for (p = low; p < high; p++) {
                if (IsOlder(p[1], p[0])) {
                    std::swap(p[0], p[1]);
                    swapped = p;
                }
            }
            high = swapped;
            swapped = last;
            for (p = high; p > low; p--) {
                // Only the forward pass inlines IsOlder.
#pragma inline_depth(0)
                if (IsOlder(p[0], p[-1])) {
#pragma inline_depth()
                    std::swap(p[-1], p[0]);
                    swapped = p;
                }
            }
            low = swapped;
        }
    }
}

// name guessed
static inline int GridDivisions(int p_span)
{
    int count = 1; // name guessed
    while (count < 8 && count + count / 2 < p_span) {
        count <<= 1;
    }
    return count;
}

// Keep y on the x87 stack while squaring x. Name guessed.
static inline float Distance(float p_x, float p_y)
{
    float y = p_y; // name guessed
    return sqrt((p_x * p_x) + y * y);
}

// The edges on the screen are built with the constructor, which decides when
// VC6 loads the next call's arguments; MEVector2's operator- fills a local.
// names guessed
static inline MEVector2 EdgeBetween(const MEVector2& p_end, const MEVector2& p_start)
{
    return MEVector2(p_end.m_x - p_start.m_x, p_end.m_y - p_start.m_y);
}

// Still different in one load: the exe reads m_face.m_vertexStart from the
// control in the last loop. Read that way here, VC6 keeps it in a register.
// FUNCTION: GRACHTEN 0x00456b30
void CWaterControl::VTable0x0c()
{
    if (g_objectList.m_unk0x00->m_unk0x08) {
        g_objectList.m_unk0x00->m_unk0x08->FUN_0044a750();
    }

    // The sun: the stage's directional light, or white from above.
    if (g_objectList.m_unk0x04 && g_objectList.m_unk0x04->m_directionalLight) {
        g_unk0x521cc0 = ((MEDirectionalLightControl*) (MELightControl*) g_objectList.m_unk0x04->m_directionalLight)->GetDirection();
        MELightControl* control = g_objectList.m_unk0x04->m_directionalLight; // name guessed
        g_unk0x521cb8 = control->m_light ? control->m_light->m_color : g_colorWhite;
    }
    else {
        g_unk0x521cc0 = MEVector3(0.57735002f, 0.57735002f, 0.57735002f);
        g_unk0x521cb8 = g_colorWhite;
    }

    // The ripples run in steps of m_unk0x160 seconds, at most three a frame.
    float now = g_game->m_time * 0.001f; // name guessed
    if (m_unk0x15c == 0.0f) {
        m_unk0x15c = now;
    }
    int steps = (now - m_unk0x15c) / m_unk0x160; // name guessed
    m_unk0x15c += steps * m_unk0x160;
    if (steps > 3) {
        steps = 3;
    }
    int phase = (now - m_unk0x15c) * 256.0f / m_unk0x160; // name guessed

    MEVector3 eye = g_unk0x522e6c->m_unk0x300.GetTranslation(); // name guessed
    const MEPlaneList& planes = g_unk0x522e6c->m_unk0x18c;     // name guessed
    METransform view = g_unk0x522e6c->m_unk0x2d0 * m_matrix;    // name guessed
    float cellSize = (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) * m_unk0xac; // name guessed
    CollectVisible(eye, planes, m_unk0x124);
    if (m_unk0x13c.size() == 0) {
        return;
    }

    std::vector<CWaterNode*>::iterator it; // name guessed
    for (it = m_unk0x14c.begin(); it != m_unk0x14c.end(); it++) {
        BufferOf(*it)->m_data->m_unk0x04 = 1;
        BufferOf(*it)->m_data->m_unk0x08 = 1;
    }

    SortNearestFirst(m_unk0x13c);
    SortOldestFirst(m_unk0x14c.begin(), m_unk0x14c.end());

    // The nearest m_unk0xa8 blocks get a grid: a block without one takes the
    // grid of the oldest block that is not among them.
    it = m_unk0x14c.begin();
    for (unsigned int i = 0; i < m_unk0x13c.size() && (int) i < m_unk0xa8; i++) {
        CWaterNode* node = m_unk0x13c[i];    // name guessed
        CWaterBuffer* buffer = BufferOf(node); // name guessed
        MEVector3 corner(node->m_x, 0.0f, node->m_y);     // name guessed
        MEVector3 right(node->m_x + 8, 0.0f, node->m_y);  // name guessed
        MEVector3 below(node->m_x, 0.0f, node->m_y + 8);  // name guessed
        MEVector2 origin = g_unk0x522e6c->Project(view.TransformPoint(corner));         // name guessed
        MEVector2 across = EdgeBetween(g_unk0x522e6c->Project(view.TransformPoint(right)), origin); // name guessed
        MEVector2 down = EdgeBetween(g_unk0x522e6c->Project(view.TransformPoint(below)), origin);   // name guessed
        CWaterCells* oldGrid = buffer->m_data; // name guessed
        if (!oldGrid) {
            CWaterNode** end = m_unk0x13c.size() > m_unk0xa8 ? m_unk0x13c.begin() + m_unk0xa8 : m_unk0x13c.end(); // name guessed
            while (std::find(m_unk0x13c.begin(), end, *it) != end) {
                it++;
            }
            buffer->m_data = BufferOf(*it)->m_data;
            BufferOf(*it)->m_data = oldGrid;
            *it = node;
            it++;
            buffer->Stir(m_unk0xb8);
        }

        // As fine as the block is large on the screen, up to 8 by 8.
        int width = Distance(across.m_x, across.m_y) / cellSize; // name guessed
        int height = Distance(down.m_x, down.m_y) / cellSize;    // name guessed
        int columns = GridDivisions(width); // name guessed
        int rows = GridDivisions(height);   // name guessed
        buffer->m_data->m_unk0x04 = columns;
        buffer->m_data->m_unk0x08 = rows;
        buffer->m_data->m_unk0x00 = g_game->m_frameCount;
    }

    for (int step = steps; step > 0; step--) {
        for (it = m_unk0x14c.begin(); it != m_unk0x14c.end(); it++) {
            CWaterCells* cells = BufferOf(*it)->m_data; // name guessed
            cells->m_current = 1 - cells->m_current;
        }
        for (it = m_unk0x14c.begin(); it != m_unk0x14c.end(); it++) {
            BufferOf(*it)->Update();
        }
    }

    if (m_unk0x13c.size() == 0) {
        return;
    }
    int vertices = 0; // name guessed
    int indices = 0;  // name guessed
    for (it = m_unk0x13c.begin(); it != m_unk0x13c.end(); it++) {
        (*it)->CountVertices(&vertices, &indices);
    }
    g_unk0x522e6c->FUN_00479850();
    g_unk0x522e6c->VTable0x18(METransform());
    g_unk0x522e6c->FUN_0047a9d0(&m_face, vertices, indices, false);
    // Reading one member through the pointer keeps the phase in a register, as
    // in the exe. One load differs: the exe reads this member from the control.
    const MEFace* face = &m_face; // name guessed
    int vertex = m_face.m_vertexStart; // name guessed
    int index = m_face.m_start;        // name guessed
    for (it = m_unk0x13c.begin(); it != m_unk0x13c.end(); it++) {
        (*it)->BuildMesh(this, m_face.m_vertices, face->m_vertexStart, &vertex, m_face.m_indices, &index, phase);
    }
    g_unk0x522e6c->DrawFaceOnce(&m_face);
    g_unk0x522e6c->FUN_00479870();
    m_unk0x13c.clear();
}

// Compare the frame numbers of the last use of the two grids. Names guessed.
// FUNCTION: GRACHTEN 0x00457370
bool IsOlder(CWaterNode* p_a, CWaterNode* p_b) // name guessed
{
    return BufferOf(p_a)->m_data->m_unk0x00 < BufferOf(p_b)->m_data->m_unk0x00;
}

// True when p_a's centre lies nearer to the camera than p_b's. The sort at
// 0x00456d9a swaps two neighbours when the second one is nearer. name guessed
// FUNCTION: GRACHTEN 0x004573b0
bool IsNearer(CWaterNode* p_a, CWaterNode* p_b)
{
    MEVector3 a = p_a->m_center - g_unk0x522e6c->m_unk0x300.GetPosition(); // name guessed
    MEVector3 b = p_b->m_center - g_unk0x522e6c->m_unk0x300.GetPosition(); // name guessed
    return a.LengthSquared() < b.LengthSquared();
}

// The block's corners are where the level asks: a block with water counts
// when one of them lies in a sector the level draws. A record without
// links counts too. names guessed
// The push_back's insert folds into another vector's in the exe.
// FUNCTION: GRACHTEN 0x00457460
void CWaterControl::CollectVisible(const MEVector3& p_eye, const MEPlaneList& p_planes, CWaterNode* p_node)
{
    // The centre and the radius make a sphere.
    if (!((const MESphere*) &p_node->m_center)->IsInside(p_planes)) {
        return;
    }

    bool leaf = p_node->m_unk0x14[0] == 0xffff
        || (p_node->m_unk0x14[0] == 0 && p_node->m_unk0x14[1] == 0 && p_node->m_unk0x14[2] == 0
            && p_node->m_unk0x14[3] == 0); // name guessed
    if (leaf) {
        if (g_objectList.m_unk0x00->m_unk0x08) {
            float x = p_node->m_x * m_matrix.m_unk0x00[0] + m_matrix.m_unk0x00[3];   // name guessed
            float z = p_node->m_y * m_matrix.m_unk0x00[10] + m_matrix.m_unk0x00[11]; // name guessed
            float width = m_matrix.m_unk0x00[0] * 8.0f;                              // name guessed
            float depth = m_matrix.m_unk0x00[10] * 8.0f;                             // name guessed
            if (!g_objectList.m_unk0x00->m_unk0x08->FUN_0044aed0(MEVector2(x, z))
                && !g_objectList.m_unk0x00->m_unk0x08->FUN_0044aed0(MEVector2(x + width, z))
                && !g_objectList.m_unk0x00->m_unk0x08->FUN_0044aed0(MEVector2(x, z + depth))
                && !g_objectList.m_unk0x00->m_unk0x08->FUN_0044aed0(MEVector2(x + width, z + depth))) {
                return;
            }
        }
        m_unk0x13c.push_back(p_node);
        return;
    }

    CWaterNode* record = p_node->Record(0); // name guessed
    if (record != NULL) {
        CollectVisible(p_eye, p_planes, record);
    }
    record = p_node->Record(1);
    if (record != NULL) {
        CollectVisible(p_eye, p_planes, record);
    }
    record = p_node->Record(2);
    if (record != NULL) {
        CollectVisible(p_eye, p_planes, record);
    }
    record = p_node->Record(3);
    if (record != NULL) {
        CollectVisible(p_eye, p_planes, record);
    }
}

// FindBuffer's steps, which the splash inlines where the height query calls
// FindBuffer. name guessed
static inline CWaterBuffer* StepTo(CWaterBuffer* p_buffer, int* p_x, int* p_y)
{
    if (*p_x >= 8) {
        *p_x -= 8;
        p_buffer = p_buffer->m_neighbours[1];
        if (p_buffer == NULL) {
            return NULL;
        }
    }
    if (*p_y >= 8) {
        *p_y -= 8;
        p_buffer = p_buffer->m_neighbours[3];
    }
    return p_buffer;
}

// Whether the cell is water. The exe tests the bit row of the buffer it
// started from, not of the one it stepped to. The if form makes the bool
// first (and al, 1) as the exe does; && tests the bit directly. name guessed
static inline bool IsWater(CWaterBuffer* p_buffer, int p_x, int p_y)
{
    if (StepTo(p_buffer, &p_x, &p_y)) {
        return (p_buffer->m_unk0x14[p_y] >> p_x) & 1;
    }
    return false;
}

// A cell of generation 0 (the current one) or 1. name guessed
static inline signed char* CellOf(CWaterBuffer* p_buffer, int p_x, int p_y, int p_generation)
{
    p_buffer = StepTo(p_buffer, &p_x, &p_y);
    if (p_buffer == NULL || p_buffer->m_data == NULL) {
        return NULL;
    }
    CWaterCells* cells = p_buffer->m_data; // name guessed
    return &cells->m_cells[p_generation == 0 ? cells->m_current : 1 - cells->m_current][p_y][p_x];
}

// Makes a splash at p_position: its height (y, clamped to a signed byte)
// is spread over the four water cells around it in both generations, each
// cell moving towards it by how near the point is. names guessed
// FUNCTION: GRACHTEN 0x004576c0
void CWaterControl::FUN_004576c0(const MEVector3& p_position)
{
    MEVector3 local = m_unk0xf4.TransformPoint(p_position); // name guessed
    int x = local.m_x; // name guessed
    int y = local.m_z; // name guessed
    if (x >= 0 && x < m_unk0xa0 && y >= 0 && y < m_unk0xa0) {
        float fx = local.m_x - x; // name guessed
        float fy = local.m_z - y; // name guessed
        int strength = local.m_y; // name guessed
        if (strength < -128) {
            strength = -128;
        }
        else if (strength > 127) {
            strength = 127;
        }
        int left = x / 8 * 8; // name guessed
        int top = y / 8 * 8;  // name guessed
        CWaterNode* node = m_unk0x124->Find(m_unk0xa0, left, top); // name guessed
        if (node) {
            x -= left;
            y -= top;
            CWaterBuffer* buffer = BufferOf(node); // name guessed
            for (int generation = 0; generation < 2; generation++) { // name guessed
                CWaterCells* cells = buffer->m_data; // name guessed
                if (cells && ((buffer->m_unk0x14[y] >> x) & 1)) {
                    signed char* cell = &cells->m_cells[generation == 0 ? cells->m_current : 1 - cells->m_current][y][x]; // name guessed
                    if (cell) {
                        *cell = ((1.0f - fx) * strength + *cell * fx) * (1.0f - fy);
                    }
                }
                if (IsWater(buffer, x + 1, y)) {
                    signed char* cell = CellOf(buffer, x + 1, y, generation); // name guessed
                    if (cell) {
                        *cell = ((1.0f - fx) * *cell + strength * fx) * (1.0f - fy);
                    }
                }
                if (IsWater(buffer, x, y + 1)) {
                    signed char* cell = CellOf(buffer, x, y + 1, generation); // name guessed
                    if (cell) {
                        *cell = ((1.0f - fx) * strength + *cell * fx) * fy;
                    }
                }
                if (IsWater(buffer, x + 1, y + 1)) {
                    signed char* cell = CellOf(buffer, x + 1, y + 1, generation); // name guessed
                    if (cell) {
                        *cell = ((1.0f - fx) * *cell + strength * fx) * fy;
                    }
                }
            }
        }
    }
}

// name guessed
static inline float Larger(float p_a, float p_b)
{
    return p_a > p_b ? p_a : p_b;
}

// Sets the ripples of every water cell within p_radius of p_position, in
// the block the position is in, to the height of the position: the blast of
// a mine. The radius is in world units, scaled to cells with the larger of
// the two grid scales. names guessed
// FUNCTION: GRACHTEN 0x00457aa0
void CWaterControl::FUN_00457aa0(const MEVector3& p_position, float p_radius)
{
    MEVector3 local = m_unk0xf4.TransformPoint(p_position); // name guessed
    float scale = Larger(m_unk0xf4.m_unk0x00[0], m_unk0xf4.m_unk0x00[10]); // name guessed
    float radius = scale * p_radius;    // name guessed
    int radiusSq = radius * radius + 0.5f; // name guessed
    int x = local.m_x; // name guessed
    int y = local.m_z; // name guessed
    if (x >= 0 && x < m_unk0xa0 && y >= 0 && y < m_unk0xa0) {
        int strength = local.m_y; // name guessed
        if (strength < -128) {
            strength = -128;
        }
        else if (strength > 127) {
            strength = 127;
        }
        int left = x / 8 * 8; // name guessed
        int top = y / 8 * 8;  // name guessed
        CWaterNode* node = m_unk0x124->Find(m_unk0xa0, left, top); // name guessed
        if (node) {
            x -= left;
            y -= top;
            CWaterBuffer* buffer = BufferOf(node); // name guessed
            if (buffer && buffer->m_data) {
                for (int i = 0; i < 8; i++) {
                    for (int j = 0; j < 8; j++) {
                        int dx = x - i; // name guessed
                        int dy = y - j; // name guessed
                        if (dy * dy + dx * dx <= radiusSq && ((buffer->m_unk0x14[j] >> i) & 1)) {
                            buffer->m_data->Current()[j][i] = strength;
                            buffer->m_data->Previous()[j][i] = strength;
                        }
                    }
                }
            }
        }
    }
}

// A cell of the ripples in either generation, found from a buffer with
// FindBuffer; NULL where there is no buffer or it has no cells. names guessed
static inline signed char* CurrentCell(CWaterBuffer* p_buffer, int p_x, int p_y)
{
    p_buffer = p_buffer->FindBuffer(&p_x, &p_y);
    if (p_buffer == NULL || p_buffer->m_data == NULL) {
        return NULL;
    }
    return &p_buffer->m_data->Current()[p_y][p_x];
}

static inline signed char* PreviousCell(CWaterBuffer* p_buffer, int p_x, int p_y)
{
    p_buffer = p_buffer->FindBuffer(&p_x, &p_y);
    if (p_buffer == NULL || p_buffer->m_data == NULL) {
        return NULL;
    }
    return &p_buffer->m_data->Previous()[p_y][p_x];
}

// The two generations blended by p_phase, out of 256. name guessed
static inline int Blend(int p_previous, int p_current, int p_phase)
{
    return (signed char) ((p_previous * (256 - p_phase) + p_current * p_phase) >> 8);
}

// The height of the cell at p_x, p_y in either generation, 0 where there is
// none. The column is a reference: the height query then works out x + 1
// before it copies y, as in the exe. names guessed
static inline int CurrentHeight(CWaterBuffer* p_buffer, const int& p_x, int p_y)
{
    signed char* cell = CurrentCell(p_buffer, p_x, p_y); // name guessed
    return cell ? *cell : 0;
}

static inline int PreviousHeight(CWaterBuffer* p_buffer, const int& p_x, int p_y)
{
    signed char* cell = PreviousCell(p_buffer, p_x, p_y); // name guessed
    return cell ? *cell : 0;
}

// The index of a generation in m_cells: 0 is the current one, 1 the previous
// one. names guessed
static inline int GenerationIndex(int p_current, int p_generation)
{
    return p_generation ? 1 - p_current : p_current;
}

// How far the current step of the ripples has run, out of 256. name guessed
static inline int RipplePhase(CWaterControl* p_water)
{
    int phase = (g_game->m_time * 0.001f - p_water->m_unk0x15c) * 256.0f / p_water->m_unk0x160; // name guessed
    if (phase < 0) {
        phase = 0;
    }
    else if (phase > 256) {
        phase = 256;
    }
    return phase;
}

// The height of the water under p_position: the ripples of the four cells
// around it, each blended between its two generations by how far the current
// step has run, interpolated between the cells and scaled by m_unk0xb0 / 127.
// 0 outside the grid. names guessed
// FUNCTION: GRACHTEN 0x00457c60
float CWaterControl::FUN_00457c60(const MEVector3& p_position)
{
    MEVector3 local = m_unk0xf4.TransformPoint(p_position); // name guessed
    int x = local.m_x; // name guessed
    int y = local.m_z; // name guessed
    if (x >= 0 && x < m_unk0xa0 && y >= 0 && y < m_unk0xa0) {
        float fx = local.m_x - x; // name guessed
        float fy = local.m_z - y; // name guessed
        int left = x / 8 * 8;     // name guessed
        int top = y / 8 * 8;      // name guessed
        CWaterNode* tree = m_unk0x124; // name guessed
        CWaterNode* node = tree->Find(m_unk0xa0, left, top); // name guessed
        if (node) {
            x -= left;
            y -= top;
            CWaterBuffer* buffer = BufferOf(node); // name guessed
            int phase = RipplePhase(this);         // name guessed

            int height; // name guessed
            if (buffer->m_data) {
                CWaterCells* cells = buffer->m_data; // name guessed
                height = Blend(cells->m_cells[GenerationIndex(cells->m_current, 1)][y][x],
                               cells->m_cells[GenerationIndex(cells->m_current, 0)][y][x], phase);
            }
            else {
                height = 0;
            }

            // One expression: the lookups then get stack slots of their own.
            return ((height * (1.0f - fx)
                     + Blend(PreviousHeight(buffer, x + 1, y), CurrentHeight(buffer, x + 1, y), phase) * fx) * (1.0f - fy)
                    + (Blend(PreviousHeight(buffer, x, y + 1), CurrentHeight(buffer, x, y + 1), phase) * (1.0f - fx)
                       + Blend(PreviousHeight(buffer, x + 1, y + 1), CurrentHeight(buffer, x + 1, y + 1), phase) * fx) * fy)
                * m_unk0xb0 * (1.0f / 127.0f);
        }
    }
    return 0.0f;
}
