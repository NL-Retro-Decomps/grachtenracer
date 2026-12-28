/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MEFRAME_H
#define PORT_MEFRAME_H

#include <SDL3/SDL.h>

#include "engine/me3dapi.h"

class MEFrameAPI;

// A texture as the device knows it: the renderers give it their own meaning.
struct MEDeviceTexture;

class MEFrameTexture : public METexture {
public:
    MEFrameTexture(MEFrameAPI* p_api) : m_api(p_api), m_texture(NULL) {}
    virtual ~MEFrameTexture();
    bool Create(std::vector<MEImage*>& p_images, const METextureOptions& p_options);

    MEFrameAPI* m_api;
    MEDeviceTexture* m_texture;
};

// What the port's renderers share: MESDLGPU (Windows and Linux) and MEWebGL (browsers).
//
// The engine draws a face at a time and reuses its vertex buffers. That is slow for
// today's devices, or not possible while they draw. So the draw calls copy what they need
// into lists, and the renderer's Flip uploads and draws the whole frame.
class MEFrameAPI : public ME3DAPI {
public:
    MEFrameAPI(SDL_Window* p_window, HWND p_hwnd);
    void SetViewport(const RECT* p_viewport);
    void SetPerspective(float p_near, float p_far, float p_fovX);
    void SetOrthographic(float p_near, float p_far, float p_halfWidth);
    // Whether the picture fills a wide window, or only its 4 by 3 middle. Between two frames.
    void SetWide(bool p_wide);
    void Clear(const MEColor& p_color);
    void ClearViewport(const MEColor& p_color);
    void ClearDepth();
    METexture* CreateTexture();
    void UpdateSize();
    MEVertexBuffer* CreateVertexBuffer(int p_count);
    HDC GetDC();
    void SetDepthMode(bool p_test, bool p_write);
    void SetBlendMode(int p_mode);
    void SetAlphaTest(bool p_on, float p_ref);
    void SetCullMode(int p_mode);
    void SetTexture(METexture* p_texture);
    void ApplyFog(const MEFog& p_fog);
    void DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount);
    void DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount);

    // Fills the 4 by 3 screen with a texture, for the videos.
    void DrawPicture(METexture* p_texture);

    // Writes the last picture to a .bmp file.
    virtual bool SaveScreenshot(const char* p_path) = 0;

    virtual MEDeviceTexture* UploadTexture(std::vector<MEImage*>& p_images, int p_levels, unsigned int* p_size) = 0;
    // A texture can be in a frame that isn't drawn yet, so it goes after that.
    void ReleaseTexture(MEDeviceTexture* p_texture);

protected:
    struct State {
        bool m_lines;
        bool m_depthTest;
        bool m_depthWrite;
        bool m_colour; // false: only the depth buffer
        int m_blendMode;
        int m_cullMode;

        int GetKey() const
        {
            return (int) m_lines | m_depthTest << 1 | m_depthWrite << 2 | m_colour << 3 | m_blendMode << 4 | m_cullMode << 6;
        }
    };

    // The uniforms of shaders/face.vert and face.frag.
    struct VertexUniforms {
        float m_matrix[16]; // by column
        float m_depthRow[4];
        float m_fog[4];
    };
    struct FragmentUniforms {
        float m_fogColour[4];
        float m_alphaTest;
        float m_padding[3];
    };

    struct Command {
        bool m_clear; // the whole screen, to m_clearColour; else a draw
        SDL_FColor m_clearColour;

        State m_state;
        MEDeviceTexture* m_texture; // NULL for a face without one
        SDL_FRect m_viewport;       // from the top left of the window
        VertexUniforms m_vertexUniforms;
        FragmentUniforms m_fragmentUniforms;
        int m_firstVertex;
        int m_firstIndex;
        int m_indexCount;
    };

    void Start(); // once the device is there
    // Makes what the picture is drawn on, when the window or PortGetEdges has changed.
    virtual bool CreateTargets() = 0;
    virtual void DestroyTexture(MEDeviceTexture* p_texture) = 0;
    static int CopyPixels(const std::vector<MEImage*>& p_images, int p_levels, MEColor* p_pixels);
    // How much larger than the window the picture is made, for this way to smooth the edges.
    void ChooseSamples(PortEdgesChoice p_edges, int* p_scale);
    void EndFrame();
    void Fail(const char* p_where);

    SDL_Window* m_window;
    bool m_started;
    int m_targetWidth; // the size of the window; m_width and m_height are the 4 by 3 screen in it
    int m_targetHeight;

    // The frame so far.
    std::vector<Command> m_commands;
    std::vector<MEVertex> m_vertices;
    std::vector<WORD> m_frameIndices; // they count from the command's first vertex

private:
    void UpdateSideSpace();
    void WidenClipPlanes();
    void Draw(const State& p_state, const MEVertex* p_vertices, int p_vertexCount, const WORD* p_indices, int p_indexCount);
    void FillViewport(const MEColor& p_color, bool p_colour);
    void DrawFlat(const State& p_state, const MEVertex* p_corners, MEDeviceTexture* p_texture);

    bool m_wide;

    // The state the next face is drawn with.
    State m_state;
    MEDeviceTexture* m_texture;
    float m_alphaTest;
    MEFog m_faceFog;

    std::vector<MEDeviceTexture*> m_released;
};

// The renderer of this system; becomes g_3dAPI.
MEFrameAPI* MakeRenderer(SDL_Window* p_window, HWND p_hwnd);

#endif // PORT_MEFRAME_H
