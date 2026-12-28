/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <math.h>
#include <stdlib.h>

#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEOpenGL, 0x430)

// FUNCTION: GRACHTEN 0x004a5950
MEOpenGL::MEOpenGL(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth, const char* p_library)
    : ME3DAPI(p_hwnd, p_width, p_height, p_windowed, p_depth), m_context(NULL)
{
    MEDebugPrint(
        "OPENGL: Create width = %d, height = %d, bpp = %d, windowed = %d\n",
        p_width,
        p_height,
        p_depth,
        p_windowed
    );
    _putenv("FX_GLIDE_NO_SPLASH=1");
    if (!m_windowed) {
        m_ok = SetFullscreen();
        if (!m_ok) {
            MEDebugPrint("OPENGL: Unable to switch resolution.\n");
            return;
        }
    }
    m_ok = MELoadOpenGL(p_library);
    if (!m_ok) {
        MEDebugPrint("OPENGL: Unable to load OpenGL DLL.\n");
        return;
    }
    PIXELFORMATDESCRIPTOR format; // name guessed
    memset(&format, 0, sizeof(format));
    format.nSize = sizeof(format);
    format.nVersion = 1;
    format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    format.iPixelType = PFD_TYPE_RGBA;
    format.cColorBits = p_depth;
    format.cDepthBits = 16;
    format.iLayerType = PFD_MAIN_PLANE;
    int index = g_ChoosePixelFormat(GetDC(), &format); // name guessed
    if (!g_SetPixelFormat(GetDC(), index, &format)) {
        MEPrintLastError();
        MEDebugPrint("OPENGL: Unable to execute SetPixelFormat.\n");
        m_ok = false;
        return;
    }
    m_context = g_wglCreateContext(GetDC());
    if (!m_context) {
        MEPrintLastError();
        MEDebugPrint("OPENGL: Unable to execute wglCreateContext.\n");
        m_ok = false;
        return;
    }
    g_wglMakeCurrent(GetDC(), m_context);
    MEDebugPrint("OPENGL: Vendor: %s.\n", g_glGetString(GL_VENDOR));
    MEDebugPrint("OPENGL: Renderer: %s.\n", g_glGetString(GL_RENDERER));
    MEDebugPrint("OPENGL: Version: %s.\n", g_glGetString(GL_VERSION));
    g_glEnable(GL_DEPTH_TEST);
    g_glEnable(GL_CULL_FACE);
    g_glFrontFace(GL_CW);
    g_glEnable(GL_TEXTURE_2D);
    g_glEnable(GL_BLEND);
    g_glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    g_glHint(GL_FOG_HINT, GL_NICEST);
    g_glEnableClientState(GL_VERTEX_ARRAY);
    g_glEnableClientState(GL_COLOR_ARRAY);
    g_glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    g_glGetIntegerv(GL_MAX_TEXTURE_SIZE, &m_maxTextureWidth);
    g_glGetIntegerv(GL_MAX_TEXTURE_SIZE, &m_maxTextureHeight);
    Initialize();
}

// FUNCTION: GRACHTEN 0x004a5c00
CString MEOpenGL::GetName()
{
    return "OpenGL";
}

// The exe calls the shared empty function 0x004b58e0, which the linker folded
// MEGLRelease into.
// FUNCTION: GRACHTEN 0x004a5c70
MEOpenGL::~MEOpenGL()
{
    Shutdown();
    if (m_context) {
        g_wglDeleteContext(m_context);
        g_wglMakeCurrent(NULL, NULL);
    }
    MEGLRelease();
    ChangeDisplaySettings(NULL, 0);
}

// FUNCTION: GRACHTEN 0x004a5cf0
bool MEOpenGL::SetFullscreen()
{
    DEVMODE mode; // name guessed
    memset(&mode, 0, sizeof(mode));
    mode.dmSize = sizeof(mode);
    mode.dmDriverExtra = 0;
    mode.dmBitsPerPel = m_bitDepth;
    mode.dmPelsWidth = m_width;
    mode.dmPelsHeight = m_height;
    mode.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
    bool ok = ChangeDisplaySettings(&mode, CDS_RESET | CDS_FULLSCREEN) == DISP_CHANGE_SUCCESSFUL; // name guessed
    if (!ok) {
        MEDebugPrint("OPENGL: Unable to switch resolution at once, trying resolution/bitdepths in separate steps.\n");
        mode.dmFields = DM_BITSPERPEL;
        ChangeDisplaySettings(&mode, CDS_RESET | CDS_FULLSCREEN);
        mode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
        ok = ChangeDisplaySettings(&mode, CDS_RESET | CDS_FULLSCREEN) == DISP_CHANGE_SUCCESSFUL;
    }
    SetWindowLong(m_hwnd, GWL_STYLE, WS_POPUP);
    SetWindowLong(m_hwnd, GWL_EXSTYLE, 0);
    SetWindowPos(m_hwnd, NULL, 0, 0, m_width, m_height, SWP_FRAMECHANGED);
    UpdateWindow(m_hwnd);
    ShowWindow(m_hwnd, SW_SHOW);
    return ok;
}

// FUNCTION: GRACHTEN 0x004a5df0
METexture* MEOpenGL::CreateTexture()
{
    return new MEOpenGLTexture();
}

// FUNCTION: GRACHTEN 0x004a5e50
MEVertexBuffer* MEOpenGL::CreateVertexBuffer(int p_count)
{
    return new MEOpenGLVertexBuffer(p_count);
}

// FUNCTION: GRACHTEN 0x004a5eb0
void MEOpenGL::SetViewport(const RECT* p_viewport)
{
    ME3DAPI::SetViewport(p_viewport);
    g_glViewport(
        m_viewport.left,
        m_height - m_viewport.bottom,
        m_viewport.right - m_viewport.left,
        m_viewport.bottom - m_viewport.top
    );
}

// FUNCTION: GRACHTEN 0x004a5ef0
void MEOpenGL::SetPerspective(float p_near, float p_far, float p_fovX)
{
    ME3DAPI::SetPerspective(p_near, p_far, p_fovX);
    GLfloat width = tan(m_fovX * 0.5f) * p_near;
    GLdouble zNear = p_near;
    GLfloat height = tan(m_fovY * 0.5f) * zNear;
    g_glMatrixMode(GL_PROJECTION);
    g_glLoadIdentity();
    g_glFrustum(-width, width, -height, height, zNear, p_far);
    // Flip z: OpenGL looks down -z.
    GLfloat flip[16];
    flip[0] = 1.0f;
    flip[1] = 0.0f;
    flip[2] = 0.0f;
    flip[3] = 0.0f;
    flip[4] = 0.0f;
    flip[5] = 1.0f;
    flip[6] = 0.0f;
    flip[7] = 0.0f;
    flip[8] = 0.0f;
    flip[9] = 0.0f;
    flip[10] = -1.0f;
    flip[11] = 0.0f;
    flip[12] = 0.0f;
    flip[13] = 0.0f;
    flip[14] = 0.0f;
    flip[15] = 1.0f;
    g_glMultMatrixf(flip);
}

// FUNCTION: GRACHTEN 0x004a6030
void MEOpenGL::SetOrthographic(float p_near, float p_far, float p_halfWidth)
{
    ME3DAPI::SetOrthographic(p_near, p_far, p_halfWidth);
    g_glMatrixMode(GL_PROJECTION);
    g_glLoadIdentity();
    g_glOrtho(-m_halfWidth, m_halfWidth, -m_halfHeight, m_halfHeight, p_near, p_far);
    // Flip z: OpenGL looks down -z.
    GLfloat flip[16];
    flip[0] = 1.0f;
    flip[1] = 0.0f;
    flip[2] = 0.0f;
    flip[3] = 0.0f;
    flip[4] = 0.0f;
    flip[5] = 1.0f;
    flip[6] = 0.0f;
    flip[7] = 0.0f;
    flip[8] = 0.0f;
    flip[9] = 0.0f;
    flip[10] = -1.0f;
    flip[11] = 0.0f;
    flip[12] = 0.0f;
    flip[13] = 0.0f;
    flip[14] = 0.0f;
    flip[15] = 1.0f;
    g_glMultMatrixf(flip);
}

// FUNCTION: GRACHTEN 0x004a6140
void MEOpenGL::SetViewTransform(const METransform& p_view)
{
    SetView(p_view);
    SetModelTransform(m_modelTransform);
}

// Convert the three rows to a column-major OpenGL matrix. names guessed
static inline void ToGLMatrix(const METransform& p_transform, float* p_matrix)
{
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 4; column++) {
            p_matrix[column * 4 + row] = p_transform.Get(row, column);
        }
    }
    p_matrix[3] = 0.0f;
    p_matrix[7] = 0.0f;
    p_matrix[11] = 0.0f;
    p_matrix[15] = 1.0f;
}

// FUNCTION: GRACHTEN 0x004a61b0
void MEOpenGL::SetModelTransform(const METransform& p_transform)
{
    ME3DAPI::SetModelTransform(p_transform);
    float matrix[16];
    ToGLMatrix(m_viewTransform * p_transform, matrix);
    g_glMatrixMode(GL_MODELVIEW);
    g_glLoadMatrixf(matrix);
}

// FUNCTION: GRACHTEN 0x004a6260
void MEOpenGL::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    MEVertex* vertices = &((MEDefVertexBuffer*) p_buffer)->m_vertices[p_firstVertex];
    g_glVertexPointer(3, GL_FLOAT, sizeof(MEVertex), &vertices->m_position);
    g_glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(MEVertex), &vertices->m_color);
    g_glTexCoordPointer(2, GL_FLOAT, sizeof(MEVertex), vertices->m_texCoord);
    g_glDrawElements(GL_LINES, p_indexCount, GL_UNSIGNED_SHORT, p_list->m_indices + p_firstIndex);
}

// FUNCTION: GRACHTEN 0x004a62d0
void MEOpenGL::DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    MEVertex* vertices = &((MEDefVertexBuffer*) p_buffer)->m_vertices[p_firstVertex];
    g_glVertexPointer(3, GL_FLOAT, sizeof(MEVertex), &vertices->m_position);
    g_glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(MEVertex), &vertices->m_color);
    g_glTexCoordPointer(2, GL_FLOAT, sizeof(MEVertex), vertices->m_texCoord);
    g_glDrawElements(GL_TRIANGLES, p_indexCount, GL_UNSIGNED_SHORT, p_list->m_indices + p_firstIndex);
}

// FUNCTION: GRACHTEN 0x004a6340
void MEOpenGL::SetPixel(const MEVector2& p_pos, const MEColor& p_color)
{
    g_glBegin(GL_POINTS);
    g_glColor3ub(p_color.m_red, p_color.m_green, p_color.m_blue);
    g_glVertex2f(p_pos.m_x, p_pos.m_y);
    g_glEnd();
}

// FUNCTION: GRACHTEN 0x004a6380
void MEOpenGL::FillRectangle(const MEVector2& p_min, const MEVector2& p_max, const MEColor&)
{
    g_glEnable(GL_SCISSOR_TEST);
    g_glScissor(
        (int) p_min.m_x,
        (int) (m_height - p_max.m_y),
        (int) (p_max.m_x - p_min.m_x),
        (int) (p_max.m_y - p_min.m_y)
    );
    g_glClearColor(0, 0, 0, 0);
    g_glClear(GL_COLOR_BUFFER_BIT);
    g_glDisable(GL_SCISSOR_TEST);
}

// FUNCTION: GRACHTEN 0x004a6400
void MEOpenGL::Clear(const MEColor& p_color)
{
    g_glDepthMask(GL_TRUE);
    g_glClearColor(p_color.m_red * (1.0 / 255.0), p_color.m_green * (1.0 / 255.0), p_color.m_blue * (1.0 / 255.0), 0);
    g_glClearDepth(1.0);
    g_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// FUNCTION: GRACHTEN 0x004a6480
void MEOpenGL::ClearDepth()
{
    g_glDepthMask(GL_TRUE);
    g_glClearDepth(1.0);
    g_glClear(GL_DEPTH_BUFFER_BIT);
}

// FUNCTION: GRACHTEN 0x004a64b0
void MEOpenGL::ClearViewport(const MEColor& p_color)
{
    g_glEnable(GL_SCISSOR_TEST);
    g_glScissor(
        m_viewport.left,
        m_height - m_viewport.bottom,
        m_viewport.right - m_viewport.left,
        m_viewport.bottom - m_viewport.top
    );
    g_glClearColor(p_color.m_red * (1.0 / 255.0), p_color.m_green * (1.0 / 255.0), p_color.m_blue * (1.0 / 255.0), 0);
    g_glClearDepth(1.0);
    g_glDepthMask(GL_TRUE);
    g_glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    g_glDisable(GL_SCISSOR_TEST);
}

// FUNCTION: GRACHTEN 0x004a6560
void MEOpenGL::Flip()
{
    g_SwapBuffers(m_targetDC ? m_targetDC : m_hdc);
}

// FUNCTION: GRACHTEN 0x004a6580
bool MEOpenGL::EndScene()
{
    ME3DAPI::EndScene();
    return true;
}

// FUNCTION: GRACHTEN 0x004a6590
void MEOpenGL::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        g_glEnable(GL_TEXTURE_2D);
        g_glBindTexture(GL_TEXTURE_2D, static_cast<MEOpenGLTexture*>(p_texture)->m_handle);
    }
    else {
        g_glDisable(GL_TEXTURE_2D);
    }
}

// FUNCTION: GRACHTEN 0x004a65d0
void MEOpenGL::SetDepthMode(bool p_test, bool p_write)
{
    g_glDepthMask(p_write);
    g_glDepthFunc(p_test ? GL_LEQUAL : GL_ALWAYS);
}

// FUNCTION: GRACHTEN 0x004a6600
void MEOpenGL::SetBlendMode(int p_mode)
{
    switch (p_mode) {
    case 0:
        g_glBlendFunc(GL_ONE, GL_ZERO);
        break;
    case 1:
        g_glBlendFunc(GL_ONE, GL_ONE);
        break;
    case 2:
        g_glBlendFunc(GL_ZERO, GL_ONE_MINUS_SRC_COLOR);
        break;
    case 3:
        g_glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        break;
    }
}

// FUNCTION: GRACHTEN 0x004a6660
void MEOpenGL::SetAlphaTest(bool p_on, float p_ref)
{
    if (!p_on) {
        g_glDisable(GL_ALPHA_TEST);
        return;
    }
    if (p_ref < 0.0f) {
        p_ref = 0.0f;
    }
    else if (p_ref > 1.0f) {
        p_ref = 1.0f;
    }
    g_glEnable(GL_ALPHA_TEST);
    g_glAlphaFunc(GL_GEQUAL, p_ref);
}

// FUNCTION: GRACHTEN 0x004a66d0
void MEOpenGL::SetCullMode(int p_mode)
{
    switch (p_mode) {
    case 0:
        g_glDisable(GL_CULL_FACE);
        break;
    case 1:
        g_glEnable(GL_CULL_FACE);
        g_glFrontFace(GL_CW);
        break;
    case 2:
        g_glEnable(GL_CULL_FACE);
        g_glFrontFace(GL_CCW);
        break;
    }
}

// FUNCTION: GRACHTEN 0x004a6720
void MEOpenGL::ApplyFog(const MEFog& p_fog)
{
    if (p_fog.m_mode) {
        g_glEnable(GL_FOG);
        switch (p_fog.m_mode) {
        case 1:
            g_glFogi(GL_FOG_MODE, GL_LINEAR);
            break;
        case 2:
            g_glFogi(GL_FOG_MODE, GL_EXP);
            break;
        case 3:
            g_glFogi(GL_FOG_MODE, GL_EXP); // OpenGL's GL_EXP2 would fit; the original also uses GL_EXP
            break;
        }
        g_glFogf(GL_FOG_START, (m_far - m_near) * p_fog.m_start + m_near);
        g_glFogf(GL_FOG_END, (m_far - m_near) * p_fog.m_end + m_near);
        g_glFogf(GL_FOG_DENSITY, p_fog.m_density);
        GLfloat color[4];
        color[0] = p_fog.m_color.m_red / 255.0;
        color[1] = p_fog.m_color.m_green / 255.0;
        color[2] = p_fog.m_color.m_blue / 255.0;
        color[3] = 0.0f;
        g_glFogfv(GL_FOG_COLOR, color);
    }
    else {
        g_glDisable(GL_FOG);
    }
}
