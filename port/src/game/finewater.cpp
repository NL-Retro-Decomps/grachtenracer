/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "finewater.h"

#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "watercontrol.h"

#include <math.h>
#include <vector>

static const float g_cellPixels = 0.5f;  // of the original's size of a cell on the screen
static const int g_mostIndices = 0xf000; // in one draw; the engine has room for 0xffff

// The patch: waves of different lengths through each other, which all fit in it a whole number of
// times, so that it fits to itself on all sides. They are as high, as long and as deep in the
// canal as the game's waves are during a race. Those need boats and walls to keep going.
class CWaterPatch {
public:
    CWaterPatch();
    void Step();
    const CWaterCells& CellsAt(int p_x, int p_y) const // of the grid
    {
        return m_cells[p_y / 8 % c_blocks][p_x / 8 % c_blocks];
    }

private:
    enum { c_blocks = 16, c_cells = c_blocks * 8, c_waves = 16, c_angles = 1024 }; // along a side; around a circle

    struct Wave {
        int m_x; // how many fit along each side
        int m_y;
        float m_speed; // angles in a step
        float m_angle;
    };

    Wave m_waves[c_waves];
    float m_heights[c_angles]; // of one wave
    CWaterCells m_cells[c_blocks][c_blocks];
};

CWaterPatch::CWaterPatch()
{
    const float circle = 6.2831853f;
    const float height = 9.0f; // of all waves together, the standard deviation
    for (int i = 0; i < c_angles; i++) {
        m_heights[i] = sinf(i * circle / c_angles) * height * sqrtf(2.0f / c_waves);
    }
    for (int i = 0; i < c_waves; i++) {
        Wave& wave = m_waves[i];
        float direction = i * 2.4f;                       // the golden angle: spread, without a pattern
        float count = 7.0f + 14.0f * i / (c_waves - 1.0f); // 18 to 6 cells long
        wave.m_x = (int) floorf(cosf(direction) * count + 0.5f);
        wave.m_y = (int) floorf(sinf(direction) * count + 0.5f);
        // The speed CWaterBuffer::Update gives a wave of this length.
        float x = cosf(wave.m_x * circle / c_cells);
        float y = cosf(wave.m_y * circle / c_cells);
        wave.m_speed = acosf((x + y + 2.0f * x * y) * 0.25f) * c_angles / circle;
        wave.m_angle = i * 389.0f;
    }
    Step();
    Step();
}

void CWaterPatch::Step()
{
    const float level = -14.0f;
    for (Wave& wave : m_waves) {
        wave.m_angle = fmodf(wave.m_angle + wave.m_speed, (float) c_angles);
    }
    for (int y = 0; y < c_cells; y++) {
        float heights[c_cells];
        for (float& height : heights) {
            height = level;
        }
        for (const Wave& wave : m_waves) {
            int angle = (int) wave.m_angle + wave.m_y * y * (c_angles / c_cells);
            for (int x = 0; x < c_cells; x++, angle += wave.m_x * (c_angles / c_cells)) {
                heights[x] += m_heights[angle & (c_angles - 1)];
            }
        }
        for (int x = 0; x < c_cells; x++) {
            CWaterCells& cells = m_cells[y / 8][x / 8];
            cells.Previous()[y % 8][x % 8] = (signed char) heights[x]; // the highest is 14 + 16 * 3.2
        }
    }
    for (int i = 0; i < c_blocks * c_blocks; i++) {
        m_cells[i / c_blocks][i % c_blocks].m_current ^= 1;
    }
}

static CWaterBuffer* BufferOf(CWaterNode* p_node)
{
    return *(CWaterBuffer**) &p_node->m_links[1];
}

// As the original's GridDivisions: 1, 2, 4 or 8 for a side of p_length pixels.
static int Divisions(const MEVector2& p_from, const MEVector2& p_to, float p_cellSize)
{
    float x = p_to.m_x - p_from.m_x;
    float y = p_to.m_y - p_from.m_y;
    float span = sqrtf(x * x + y * y) / p_cellSize;
    int count = 1;
    while (count < 8 && count + count / 2 < span) {
        count *= 2;
    }
    return count;
}

void PortDrawFineWater(CWaterControl* p_water, const METransform& p_view, int p_steps, int p_phase)
{
    static CWaterPatch* patch = new CWaterPatch;
    for (int step = 0; step < p_steps; step++) {
        patch->Step();
    }

    std::vector<CWaterNode*>& nodes = p_water->m_visibleNodes;
    static std::vector<CWaterCells> lent;
    static std::vector<CWaterBuffer*> borrowers;
    lent.resize(nodes.size()); // now, because the blocks point into it
    borrowers.clear();
    float cellSize = (g_3dAPI->m_viewport.bottom - g_3dAPI->m_viewport.top) * p_water->m_cellScreenSize * g_cellPixels;
    for (CWaterNode* node : nodes) {
        CWaterBuffer* buffer = BufferOf(node);
        if (!buffer->m_data) {
            CWaterCells& cells = lent[borrowers.size()];
            cells = patch->CellsAt(node->m_x, node->m_y);
            for (int y = 0; y < 8; y++) {
                for (int x = 0; x < 8; x++) {
                    if (!(buffer->m_waterBits[y] >> x & 1)) {
                        cells.m_cells[0][y][x] = 0;
                        cells.m_cells[1][y][x] = 0;
                    }
                }
            }
            buffer->m_data = &cells;
            borrowers.push_back(buffer);
        }
        MEVector2 corner = g_3dAPI->Project(p_view.TransformPoint(MEVector3(node->m_x, 0.0f, node->m_y)));
        MEVector2 right = g_3dAPI->Project(p_view.TransformPoint(MEVector3(node->m_x + 8, 0.0f, node->m_y)));
        MEVector2 below = g_3dAPI->Project(p_view.TransformPoint(MEVector3(node->m_x, 0.0f, node->m_y + 8)));
        // The original starts each frame with 1, so it doesn't notice these.
        buffer->m_data->m_columns = Divisions(corner, right, cellSize);
        buffer->m_data->m_rows = Divisions(corner, below, cellSize);
    }

    g_3dAPI->PushModelTransform();
    g_3dAPI->SetModelTransform(METransform());
    MEFace& face = p_water->m_face;
    for (size_t first = 0; first < nodes.size();) {
        int vertices = 0;
        int indices = 0;
        size_t end = first;
        while (end < nodes.size() && indices < g_mostIndices) { // a block has at most 387
            nodes[end++]->CountVertices(&vertices, &indices);
        }
        g_3dAPI->AllocateFace(&face, vertices, indices, false);
        int vertex = face.m_vertexStart;
        int index = face.m_start;
        for (; first < end; first++) {
            nodes[first]->BuildMesh(p_water, face.m_vertices, face.m_vertexStart, &vertex, face.m_indices, &index, p_phase);
        }
        g_3dAPI->DrawFaceOnce(&face);
    }
    g_3dAPI->PopModelTransform();

    for (CWaterBuffer* buffer : borrowers) {
        buffer->m_data = NULL;
    }
    nodes.clear();
}
