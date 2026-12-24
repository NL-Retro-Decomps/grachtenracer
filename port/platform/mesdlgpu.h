#ifndef PORT_MESDLGPU_H
#define PORT_MESDLGPU_H

#include <SDL3/SDL.h>

#include "engine/me3dapi.h"

class MESDLGPU;

// A texture of MESDLGPU.
class MESDLGPUTexture : public METexture {
public:
    MESDLGPUTexture(MESDLGPU* p_api) : m_api(p_api), m_texture(NULL) {}
    virtual ~MESDLGPUTexture();
    bool Create(std::vector<MEImage*>& p_images, const METextureOptions& p_options);

    MESDLGPU* m_api;
    SDL_GPUTexture* m_texture;
};

// The port's renderer: the engine's 3D API on SDL_GPU, next to the original's
// Direct3D, OpenGL and the others.
//
// The engine draws a face at a time and reuses its vertex buffers, but SDL_GPU
// wants all vertices uploaded before the drawing starts. So the draw calls copy
// what they need into lists, and Flip uploads and draws the whole frame.
class MESDLGPU : public ME3DAPI {
public:
    MESDLGPU(SDL_Window* p_window, HWND p_hwnd);
    virtual ~MESDLGPU();
    CString GetName();
    void SetViewport(const RECT* p_viewport);
    void SetPerspective(float p_near, float p_far, float p_fovX);
    void SetOrthographic(float p_near, float p_far, float p_halfWidth);
    // Whether the picture fills a wide window, or only its 4 by 3 middle. Between two frames.
    void SetWide(bool p_wide);
    void Clear(const MEColor& p_color);
    void ClearViewport(const MEColor& p_color);
    void ClearDepth();
    METexture* CreateTexture();
    void Flip();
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

    // Writes the last picture to a .bmp file.
    bool SaveScreenshot(const char* p_path);

    // A texture can be in a frame that isn't drawn yet, so it goes after that.
    void ReleaseTexture(SDL_GPUTexture* p_texture);
    SDL_GPUTexture* UploadTexture(std::vector<MEImage*>& p_images, int p_levels, unsigned int* p_size);

private:
    // How a face is drawn, as far as SDL_GPU puts it in a pipeline object.
    struct PipelineState {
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

        SDL_GPUGraphicsPipeline* m_pipeline;
        SDL_GPUTexture* m_texture;
        SDL_GPUViewport m_viewport;
        VertexUniforms m_vertexUniforms;
        FragmentUniforms m_fragmentUniforms;
        int m_firstVertex;
        int m_firstIndex;
        int m_indexCount;
    };

    bool CreateObjects();
    bool CreateTargets(int p_width, int p_height);
    void UpdateSideSpace();
    void WidenClipPlanes();
    SDL_GPUGraphicsPipeline* GetPipeline(const PipelineState& p_state);
    void Draw(const PipelineState& p_state, const MEVertex* p_vertices, int p_vertexCount, const WORD* p_indices, int p_indexCount);
    void FillViewport(const MEColor& p_color, bool p_colour);
    bool Upload(SDL_GPUCommandBuffer* p_commands);
    void Replay(SDL_GPUCommandBuffer* p_commands);
    void EndFrame();
    void Fail(const char* p_where);

    SDL_Window* m_window;
    SDL_GPUDevice* m_device;
    SDL_GPUShader* m_vertexShader;
    SDL_GPUShader* m_fragmentShader;
    SDL_GPUSampler* m_sampler;
    SDL_GPUTexture* m_white;       // for faces without a texture
    SDL_GPUTexture* m_colorTarget; // the picture; Flip copies it to the window
    SDL_GPUTexture* m_depthTarget;
    SDL_GPUTextureFormat m_depthFormat;
    int m_targetWidth; // the size of the window; m_width and m_height are the 4 by 3 screen in it
    int m_targetHeight;
    bool m_wide;
    SDL_GPUBuffer* m_vertexBuffer;
    SDL_GPUBuffer* m_indexBuffer;
    SDL_GPUTransferBuffer* m_transferBuffer;
    Uint32 m_vertexBytes; // the sizes of the three
    Uint32 m_indexBytes;
    Uint32 m_transferBytes;

    // The state the next face is drawn with.
    PipelineState m_state;
    SDL_GPUTexture* m_texture;
    float m_alphaTest;
    MEFog m_faceFog;

    // The frame so far.
    std::vector<Command> m_commands;
    std::vector<MEVertex> m_vertices;
    std::vector<WORD> m_frameIndices;

    std::map<int, SDL_GPUGraphicsPipeline*> m_pipelines;
    std::vector<SDL_GPUTexture*> m_released;
};

#endif // PORT_MESDLGPU_H
