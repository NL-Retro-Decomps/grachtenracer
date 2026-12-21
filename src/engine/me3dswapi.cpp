#include <math.h>

#include "engine/me3dapi.h"
#include "engine/methreedwords.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004a4b60
void ME3DSWAPI::VTable0x0c(float p_near, float p_far, float p_c)
{
    ME3DAPI::VTable0x0c(p_near, p_far, p_c);
    SetProjection();
}

// FUNCTION: GRACHTEN 0x004a4b90
void ME3DSWAPI::VTable0x10(float p_near, float p_far, float p_c)
{
    ME3DAPI::VTable0x10(p_near, p_far, p_c);
    SetProjection();
}

// The original has no exception frame here; ours protects the base class
// while operator delete runs.

// FUNCTION: GRACHTEN 0x004a4bc0
void ME3DSWAPI::VTable0x14(const METransform& p_view)
{
    SetView(p_view);
    m_unk0x42c = m_unk0x2d0 * m_unk0x330;
}

// FUNCTION: GRACHTEN 0x004a4c50
void ME3DSWAPI::VTable0x18(const METransform& p_transform)
{
    ME3DAPI::VTable0x18(p_transform);
    m_unk0x42c = m_unk0x2d0 * m_unk0x330;
}

// FUNCTION: GRACHTEN 0x004a4cb0
MEVertexBuffer* ME3DSWAPI::CreateVertexBuffer(int p_count)
{
    return new MEDefVertexBuffer(p_count);
}

// FUNCTION: GRACHTEN 0x004b1af0
ME3DSWAPI::ME3DSWAPI(HWND p_hwnd, int p_width, int p_height, bool p_unk0x18, int p_depth)
    : ME3DAPI(p_hwnd, p_width, p_height, p_unk0x18, p_depth), m_unk0x474(0), m_unk0x478(NULL)
{
}

// FUNCTION: GRACHTEN 0x004b1b90
ME3DSWAPI::~ME3DSWAPI()
{
    delete m_unk0x478;
}

// FUNCTION: GRACHTEN 0x004b1bc0
void ME3DSWAPI::SetProjection()
{
    float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
    float focal = halfWidth / tan(m_fovX * 0.5f);
    if (m_projection == 1) {
        m_scaleX = focal;
        m_centerX = (m_viewport.right + m_viewport.left) / 2;
        m_scaleY = -focal;
        m_centerY = (m_viewport.bottom + m_viewport.top) / 2;
        m_depthScale = g_maxDepth / (m_far - m_near);
        m_depthOffset = -(m_depthScale * m_near);
    }
    else {
        m_scaleX = halfWidth / m_unk0x40;
        m_centerX = (m_viewport.right + m_viewport.left) / 2;
        m_scaleY = -((m_viewport.bottom - m_viewport.top) * 0.5f / m_unk0x44);
        m_centerY = (m_viewport.bottom + m_viewport.top) / 2;
        m_depthScale = g_maxDepth * 0.5f / m_far;
        m_depthOffset = g_maxDepth * 0.5f;
    }
}

// FUNCTION: GRACHTEN 0x004b1cf0
void ME3DSWAPI::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
}

// Moves the vertices by m_unk0x42c into m_unk0x478, then draws the indexed
// triangles one by one: skips those that face away, clips them by the planes
// at m_unk0x48, puts the corners on the screen (in perspective or straight)
// inside the viewport and fills them with DrawPolygon. names guessed
// 57%: the exe builds the polygon's vertices with the out-of-line zeroing
// constructor 0x00404520 (see engine/methreedwords.h) and zeroes the new
// array in a loop, keeps the largest depth on the FPU through the loop and
// works out the cross product in another order.
struct CSWVertex { // SIZE 0x24, name guessed
    CThreeDwords m_position; // 0x00, name guessed
    CThreeDwords m_normal;   // 0x0c, name guessed
    MEColor m_color;         // 0x18, name guessed
    float m_texCoord[2];     // 0x1c, name guessed
#pragma inline_depth(0)
    CSWVertex()
    {
        m_texCoord[0] = 0.0f;
        m_texCoord[1] = 0.0f;
    }
#pragma inline_depth()
};

struct CSWPolygon { // SIZE 0x2d4, name guessed
    int m_count;               // 0x00, name guessed
    CSWVertex m_vertices[20];  // 0x04, name guessed
};

struct CSWPoint { // SIZE 0x0c, name guessed
    float m_x; // 0x00, name guessed
    float m_y; // 0x04, name guessed
    float m_z; // 0x08, name guessed
    CSWPoint() : m_x(0.0f), m_y(0.0f), m_z(0.0f) {}
};

// FUNCTION: GRACHTEN 0x004b1d00
void ME3DSWAPI::DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    CSWPolygon polygonBuf; // name guessed
    MEPolygon& polygon = (MEPolygon&) polygonBuf; // name guessed
    polygon.m_count = 0;

    if (p_vertexCount > m_unk0x474) {
        m_unk0x474 = p_vertexCount;
        delete m_unk0x478;
        m_unk0x478 = (MEVector3*) new CSWPoint[m_unk0x474];
    }

    p_buffer->VTable0x0c(1);
    for (int i = 0; i < p_vertexCount; i++) { // name guessed
        m_unk0x478[i] = m_unk0x42c.TransformPoint(p_buffer->m_vertices[p_firstVertex + i].m_position);
    }

    float left = m_viewport.left;     // name guessed
    float right = m_viewport.right;   // name guessed
    float top = m_viewport.top;       // name guessed
    float bottom = m_viewport.bottom; // name guessed

    for (int index = p_firstIndex; index < p_firstIndex + p_indexCount; index += 3) { // name guessed
        polygon.m_count = 3;
        WORD* indices = p_list->m_indices + index; // name guessed
        for (int j = 0; j < 3; j++) {               // name guessed
            int vertex = *indices++;                // name guessed
            MEVertex& source = p_buffer->m_vertices[p_firstVertex + vertex]; // name guessed
            polygon.m_vertices[j].m_position = m_unk0x478[vertex];
            polygon.m_vertices[j].m_color = source.m_color;
            polygon.m_vertices[j].m_texCoord[0] = source.m_texCoord[0];
            polygon.m_vertices[j].m_texCoord[1] = source.m_texCoord[1];
        }

        MEVector3 edge = polygon.m_vertices[1].m_position - polygon.m_vertices[0].m_position;  // name guessed
        MEVector3 edge2 = polygon.m_vertices[2].m_position - polygon.m_vertices[0].m_position; // name guessed
        MEVector3 normal = edge.Cross(edge2);                                                   // name guessed
        if (normal.Dot(polygon.m_vertices[0].m_position) < 0.0f) {
            continue;
        }
        if (!polygon.ClipAll(m_unk0x48)) {
            continue;
        }

        int k; // name guessed
        if (m_projection == 1) {
            for (k = 0; k < polygon.m_count; k++) {
                MEVector3& position = polygon.m_vertices[k].m_position; // name guessed
                position.m_x = position.m_x * m_scaleX / position.m_z + m_centerX;
                position.m_y = m_scaleY * position.m_y / position.m_z + m_centerY;
                position.m_z = position.m_z * m_depthScale + m_depthOffset;
                if (position.m_x < left) {
                    position.m_x = left;
                }
                else if (position.m_x > right) {
                    position.m_x = right;
                }
                if (position.m_y < top) {
                    position.m_y = top;
                }
                else if (position.m_y > bottom) {
                    position.m_y = bottom;
                }
                if (position.m_z < 0.0f) {
                    position.m_z = 0.0f;
                }
                else if (g_maxDepth < position.m_z) {
                    position.m_z = g_maxDepth;
                }
            }
        }
        else {
            for (k = 0; k < polygon.m_count; k++) {
                MEVector3& position = polygon.m_vertices[k].m_position; // name guessed
                position.m_x = m_scaleX * position.m_x + m_centerX;
                position.m_z = 1.0f;
                position.m_y = m_scaleY * position.m_y + m_centerY;
                if (position.m_x < left) {
                    position.m_x = left;
                }
                else if (position.m_x > right) {
                    position.m_x = right;
                }
                if (position.m_y < top) {
                    position.m_y = top;
                }
                else if (position.m_y > bottom) {
                    position.m_y = bottom;
                }
            }
        }
        DrawPolygon(&polygon);
    }
    p_buffer->VTable0x10();
}

