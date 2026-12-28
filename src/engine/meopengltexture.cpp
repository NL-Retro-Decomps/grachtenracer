/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/medx5.h"
#include "engine/meimage.h"
#include "engine/memath.h"

#include <d3d.h>

extern MEColor g_colorKey;
bool MEDX5CheckResult(HRESULT p_result, const char* p_function);
bool MED3DCheckResult(HRESULT p_result, const char* p_function);

// FUNCTION: GRACHTEN 0x004b5910
MEOpenGLTexture::MEOpenGLTexture() : m_handle(0)
{
}

// FUNCTION: GRACHTEN 0x004b5950
MEOpenGLTexture::~MEOpenGLTexture()
{
    if (m_handle) {
        g_glDeleteTextures(1, &m_handle);
    }
}

// FUNCTION: GRACHTEN 0x004b59b0
bool MEOpenGLTexture::Create(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    int levels = 0; // name guessed
    m_memorySize = 0;
    if (p_options.m_mipmaps) {
        levels = p_images.size();
    }
    else {
        levels = 1;
    }
    m_width = p_images[0]->m_width;
    m_height = p_images[0]->m_height;
    g_glGenTextures(1, (GLuint*) &m_handle);
    g_glBindTexture(GL_TEXTURE_2D, m_handle);
    g_glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    g_glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    g_glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    g_glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, levels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    for (int i = 0; i < levels; i++) {
        MEImage* image = p_images[i]; // name guessed
        image->ToRGBA();
        g_glTexImage2D(
            GL_TEXTURE_2D, i, image->m_hasAlpha ? GL_RGBA16 : GL_RGB16, image->m_width, image->m_height, 0,
            GL_BGRA_EXT, GL_UNSIGNED_BYTE, image->m_pixels
        );
        m_memorySize += image->m_width * image->m_height * 2;
    }
    return true;
}
