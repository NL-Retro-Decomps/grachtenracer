/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "meframe.h"

#include "engine/meimage.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

MEFrameAPI::MEFrameAPI(SDL_Window* p_window, HWND p_hwnd)
    : ME3DAPI(p_hwnd, 0, 0, true, 32), m_window(p_window), m_started(false), m_targetWidth(1), m_targetHeight(1),
      m_wide(true), m_texture(NULL), m_alphaTest(0.0f), m_faceFog(0)
{
    m_state.m_lines = false;
    m_state.m_depthTest = true;
    m_state.m_depthWrite = true;
    m_state.m_colour = true;
    m_state.m_blendMode = 0;
    m_state.m_cullMode = 1;
    m_maxTextureWidth = 2048;
    m_maxTextureHeight = 2048;
}

// As the base does it, but only once the renderer has its device.
void MEFrameAPI::Start()
{
    m_started = true;
    Initialize();
}

// The levels of a texture below each other, in the byte order of MEColor.
int MEFrameAPI::CopyPixels(const std::vector<MEImage*>& p_images, int p_levels, MEColor* p_pixels)
{
    int count = 0;
    for (int i = 0; i < p_levels; i++) {
        const MEImage* image = p_images[i];
        for (int j = 0; j < image->m_width * image->m_height; j++) {
            p_pixels[count++] = image->m_pixels ? image->m_pixels[j] : image->m_palette[image->m_indices[j]];
        }
    }
    // Only an image with alpha is see-through.
    if (!p_images[0]->m_hasAlpha) {
        for (int i = 0; i < count; i++) {
            p_pixels[i].m_alpha = 0xff;
        }
    }
    return count;
}

MEFrameTexture::~MEFrameTexture()
{
    // Without a 3D API the device is gone, and the textures with it.
    if (g_3dAPI == m_api) {
        m_api->ReleaseTexture(m_texture);
    }
}

bool MEFrameTexture::Create(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    m_width = p_images[0]->m_width;
    m_height = p_images[0]->m_height;
    // Every level has half the size of the one before.
    int levels = 1;
    while (p_options.m_mipmaps && levels < (int) p_images.size()
           && p_images[levels]->m_width == SDL_max(m_width >> levels, 1)
           && p_images[levels]->m_height == SDL_max(m_height >> levels, 1)) {
        levels++;
    }
    m_texture = m_api->UploadTexture(p_images, levels, &m_memorySize);
    return m_texture != NULL;
}

void MEFrameAPI::Fail(const char* p_where)
{
    MEDebugPrint("%s: Error in %s: %s\n", (LPCTSTR) GetName(), p_where, SDL_GetError());
    m_ok = false;
}

void MEFrameAPI::UpdateSize()
{
    ME3DAPI::UpdateSize();
    m_targetWidth = SDL_max(m_width, 1);
    m_targetHeight = SDL_max(m_height, 1);
    if (m_started && !CreateTargets()) {
        Fail("resizing");
    }
    // The biggest screen of 4 by 3 in the window.
    if (m_width * 3 > m_height * 4) {
        m_width = SDL_max(m_height * 4 / 3, 1);
    }
    else {
        m_height = SDL_max(m_width * 3 / 4, 1);
    }
    UpdateSideSpace();
    SetViewport(NULL); // a race only sets it when it starts
}

void MEFrameAPI::SetWide(bool p_wide)
{
    if (p_wide != m_wide) {
        m_wide = p_wide;
        UpdateSideSpace();
    }
}

void MEFrameAPI::UpdateSideSpace()
{
    PortSetSideSpace(m_wide && m_width > 0 ? (float) (m_targetWidth - m_width) / (2 * m_width) : 0.0f);
    if (m_started) {
        Clear(g_colorBlack); // beside the menus nothing else is drawn
    }
}

METexture* MEFrameAPI::CreateTexture()
{
    return new MEFrameTexture(this);
}

void MEFrameAPI::ReleaseTexture(MEDeviceTexture* p_texture)
{
    if (p_texture) {
        if (m_texture == p_texture) {
            m_texture = NULL;
        }
        m_released.push_back(p_texture);
    }
}

MEVertexBuffer* MEFrameAPI::CreateVertexBuffer(int p_count)
{
    return new MEDefVertexBuffer(p_count);
}

HDC MEFrameAPI::GetDC()
{
    return NULL;
}

void MEFrameAPI::SetViewport(const RECT* p_viewport)
{
    // The base draws its queue first, in the old viewport.
    ME3DAPI::SetViewport(p_viewport);
}

void MEFrameAPI::SetPerspective(float p_near, float p_far, float p_fovX)
{
    ME3DAPI::SetPerspective(p_near, p_far, p_fovX);
    WidenClipPlanes();
}

void MEFrameAPI::SetOrthographic(float p_near, float p_far, float p_halfWidth)
{
    ME3DAPI::SetOrthographic(p_near, p_far, p_halfWidth);
    WidenClipPlanes();
}

// What is only beside the 4 by 3 screen has to be drawn too.
void MEFrameAPI::WidenClipPlanes()
{
    float space = PortSideSpace();
    if (space <= 0.0f) {
        return;
    }
    RECT viewport = m_viewport;
    float fov = m_fovX;
    float halfWidth = m_halfWidth;
    m_viewport.right += (LONG) ceil((viewport.right - viewport.left) * space * 2.0f);
    m_fovX = PortWideAngle(fov);
    m_halfWidth *= 1.0f + 2.0f * space;
    UpdateClipPlanes();
    m_viewport = viewport;
    m_fovX = fov;
    m_halfWidth = halfWidth;
}

void MEFrameAPI::SetDepthMode(bool p_test, bool p_write)
{
    m_state.m_depthTest = p_test;
    m_state.m_depthWrite = p_write;
}

void MEFrameAPI::SetBlendMode(int p_mode)
{
    m_state.m_blendMode = p_mode;
}

void MEFrameAPI::SetAlphaTest(bool p_on, float p_ref)
{
    m_alphaTest = p_on ? SDL_clamp(p_ref, 0.0f, 1.0f) : 0.0f;
}

void MEFrameAPI::SetCullMode(int p_mode)
{
    m_state.m_cullMode = p_mode;
}

void MEFrameAPI::SetTexture(METexture* p_texture)
{
    m_texture = p_texture ? static_cast<MEFrameTexture*>(p_texture)->m_texture : NULL;
}

void MEFrameAPI::ApplyFog(const MEFog& p_fog)
{
    m_faceFog = p_fog;
}

void MEFrameAPI::Clear(const MEColor& p_color)
{
    if (!m_wide && !(p_color == g_colorBlack)) {
        Clear(g_colorBlack);
        ClearViewport(p_color);
        return;
    }
    // Nothing drawn before it is seen.
    m_commands.clear();
    m_vertices.clear();
    m_frameIndices.clear();
    Command command = {};
    command.m_clear = true;
    command.m_clearColour = SDL_FColor{p_color.m_red / 255.0f, p_color.m_green / 255.0f, p_color.m_blue / 255.0f, 1.0f};
    m_commands.push_back(command);
}

void MEFrameAPI::ClearViewport(const MEColor& p_color)
{
    FillViewport(p_color, true);
}

void MEFrameAPI::ClearDepth()
{
    FillViewport(g_colorBlack, false);
}

// Clears the viewport by drawing two triangles at the far end of the depth buffer.
void MEFrameAPI::FillViewport(const MEColor& p_color, bool p_colour)
{
    MEVertex corners[4];
    for (int i = 0; i < 4; i++) {
        corners[i].m_position = MEVector3(i == 1 || i == 2 ? 1.0f : -1.0f, i >= 2 ? 1.0f : -1.0f, 1.0f);
        corners[i].m_color = p_color;
    }
    State state = {};
    state.m_depthWrite = true;
    state.m_colour = p_colour;
    DrawFlat(state, corners, NULL);
}

void MEFrameAPI::DrawPicture(METexture* p_texture)
{
    SetViewport(NULL); // a race can leave another one
    Clear(g_colorBlack);
    // To the middle of the pixels at the edges: beyond that the other side is mixed in.
    float x = 0.5f / p_texture->m_width;
    float y = 0.5f / p_texture->m_height;
    MEVertex corners[4];
    for (int i = 0; i < 4; i++) {
        bool right = i == 1 || i == 2;
        bool top = i >= 2;
        corners[i].m_position = MEVector3(right ? 1.0f : -1.0f, top ? 1.0f : -1.0f, 0.0f);
        corners[i].m_color = g_colorWhite;
        corners[i].m_texCoord[0] = right ? 1.0f - x : x;
        corners[i].m_texCoord[1] = top ? y : 1.0f - y;
    }
    State state = {};
    state.m_colour = true;
    DrawFlat(state, corners, static_cast<MEFrameTexture*>(p_texture)->m_texture);
}

// Two triangles, with the corners where they are on the screen: -1 to 1, up and to the right.
void MEFrameAPI::DrawFlat(const State& p_state, const MEVertex* p_corners, MEDeviceTexture* p_texture)
{
    static const WORD indices[6] = {0, 1, 2, 0, 2, 3};
    MEDeviceTexture* texture = m_texture;
    float alphaTest = m_alphaTest;
    m_texture = p_texture;
    m_alphaTest = 0.0f;
    Draw(p_state, p_corners, 4, indices, 6);
    m_texture = texture;
    m_alphaTest = alphaTest;
    if (!m_commands.empty()) {
        VertexUniforms& uniforms = m_commands.back().m_vertexUniforms;
        memset(&uniforms, 0, sizeof(uniforms));
        for (int i = 0; i < 4; i++) {
            uniforms.m_matrix[i * 5] = 1.0f;
        }
    }
}

void MEFrameAPI::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    State state = m_state;
    state.m_lines = true;
    Draw(state, p_buffer->m_vertices + p_firstVertex, p_vertexCount, p_list->m_indices + p_firstIndex, p_indexCount);
}

void MEFrameAPI::DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    Draw(m_state, p_buffer->m_vertices + p_firstVertex, p_vertexCount, p_list->m_indices + p_firstIndex, p_indexCount);
}

// Adds a draw to the frame. The indices count from the first vertex.
void MEFrameAPI::Draw(const State& p_state, const MEVertex* p_vertices, int p_vertexCount, const WORD* p_indices, int p_indexCount)
{
    float width = m_viewport.right - m_viewport.left;
    float height = m_viewport.bottom - m_viewport.top;
    if (!m_ok || p_vertexCount <= 0 || p_indexCount <= 0 || width <= 0.0f || height <= 0.0f) {
        return;
    }
    Command command = {};
    command.m_state = p_state;
    command.m_texture = m_texture;
    // A wide picture has the 4 by 3 one in its middle.
    float side = width * PortSideSpace();
    command.m_viewport.x = (m_targetWidth - m_width) / 2 + m_viewport.left - side;
    command.m_viewport.y = (m_targetHeight - m_height) / 2 + m_viewport.top;
    command.m_viewport.w = width + 2.0f * side;
    command.m_viewport.h = height;

    // The projection of MED3D::SetPerspective and SetOrthographic: x, y and z
    // are scaled, z also moves, and in a perspective one w is the distance.
    float scaleX, scaleY, scaleZ, moveZ;
    bool perspective = m_projection == 1;
    if (perspective) {
        scaleX = 1.0f / tan(m_fovX * 0.5f);
        scaleY = 1.0f / tan(m_fovY * 0.5f);
        scaleZ = m_far / (m_far - m_near);
    }
    else {
        scaleX = 1.0f / m_halfWidth;
        scaleY = 1.0f / m_halfHeight;
        scaleZ = 1.0f / (m_far - m_near);
    }
    scaleX *= width / command.m_viewport.w;
    moveZ = -scaleZ * m_near;
    METransform modelView = m_viewTransform * m_modelTransform;
    VertexUniforms& uniforms = command.m_vertexUniforms;
    for (int column = 0; column < 4; column++) {
        float z = modelView.Get(2, column);
        float one = column == 3 ? 1.0f : 0.0f;
        uniforms.m_matrix[column * 4 + 0] = modelView.Get(0, column) * scaleX;
        uniforms.m_matrix[column * 4 + 1] = modelView.Get(1, column) * scaleY;
        uniforms.m_matrix[column * 4 + 2] = z * scaleZ + one * moveZ;
        uniforms.m_matrix[column * 4 + 3] = perspective ? z : one;
        uniforms.m_depthRow[column] = z;
    }
    uniforms.m_fog[0] = m_faceFog.m_mode;
    uniforms.m_fog[1] = (m_far - m_near) * m_faceFog.m_start + m_near;
    uniforms.m_fog[2] = (m_far - m_near) * m_faceFog.m_end + m_near;
    uniforms.m_fog[3] = m_faceFog.m_density;
    command.m_fragmentUniforms.m_fogColour[0] = m_faceFog.m_color.m_red / 255.0f;
    command.m_fragmentUniforms.m_fogColour[1] = m_faceFog.m_color.m_green / 255.0f;
    command.m_fragmentUniforms.m_fogColour[2] = m_faceFog.m_color.m_blue / 255.0f;
    command.m_fragmentUniforms.m_alphaTest = m_alphaTest;

    command.m_firstVertex = m_vertices.size();
    command.m_firstIndex = m_frameIndices.size();
    command.m_indexCount = p_indexCount;
    m_vertices.insert(m_vertices.end(), p_vertices, p_vertices + p_vertexCount);
    m_frameIndices.insert(m_frameIndices.end(), p_indices, p_indices + p_indexCount);
    m_commands.push_back(command);
}

// Twice as large and then made smaller again, all of the picture gets smoother; each edge of
// a shape is also drawn with four samples a pixel. A very large window has small pixels, and
// not every device can go beyond it.
void MEFrameAPI::ChooseSamples(PortEdgesChoice p_edges, int* p_scale)
{
    *p_scale = p_edges == PORT_EDGES_SMOOTHER && SDL_max(m_targetWidth, m_targetHeight) <= 4096 ? 2 : 1;
}

void MEFrameAPI::EndFrame()
{
    m_commands.clear();
    m_vertices.clear();
    m_frameIndices.clear();
    for (unsigned int i = 0; i < m_released.size(); i++) {
        DestroyTexture(m_released[i]);
    }
    m_released.clear();
}
