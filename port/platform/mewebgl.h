/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MEWEBGL_H
#define PORT_MEWEBGL_H

#include <GLES3/gl3.h>

#include "meframe.h"

// The renderer for browsers: the engine's 3D API on WebGL 2, because SDL_GPU has nothing
// for them. It draws the same as MESDLGPU, with the same shaders in another dialect.
class MEWebGL : public MEFrameAPI {
public:
    MEWebGL(SDL_Window* p_window, HWND p_hwnd);
    virtual ~MEWebGL();
    CString GetName();
    void Flip();
    bool SaveScreenshot(const char* p_path);
    MEDeviceTexture* UploadTexture(std::vector<MEImage*>& p_images, int p_levels, unsigned int* p_size);

private:
    bool CreateObjects();
    bool CreateTargets();
    void DestroyTexture(MEDeviceTexture* p_texture);
    void SetState(const State& p_state);

    SDL_GLContext m_context;
    GLuint m_program;
    GLint m_matrix; // where the shaders have their uniforms
    GLint m_depthRow;
    GLint m_fog;
    GLint m_fogColour;
    GLint m_alphaTest;
    GLuint m_sampler;
    GLuint m_sharpSampler; // for the enhanced game
    MEDeviceTexture* m_white; // for faces without a texture
    // The picture. Flip copies it to the page, which can't keep one for a screenshot, or
    // for a frame that adds to the last one.
    GLuint m_target;
    GLuint m_colour;
    // What the draws go to. With several samples a pixel it is another one, which goes to
    // m_target when the frame is done; else the same.
    GLuint m_drawTarget;
    GLuint m_sampleColour;
    GLuint m_depth;
    int m_madeWidth; // the size of m_target, and what it was made for
    int m_madeHeight;
    PortEdgesChoice m_madeEdges;
    int m_scale; // how many times as large as the window
    GLuint m_vertexArray;
    GLuint m_vertexBuffer;
    GLuint m_indexBuffer;
    std::vector<Uint32> m_indices; // of the frame, from its first vertex: WebGL has no other way
};

#endif // PORT_MEWEBGL_H
