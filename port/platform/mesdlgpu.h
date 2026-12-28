/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MESDLGPU_H
#define PORT_MESDLGPU_H

#include "meframe.h"

// The renderer for Windows and Linux: the engine's 3D API on SDL_GPU, next to the
// original's Direct3D, OpenGL and the others.
class MESDLGPU : public MEFrameAPI {
public:
    MESDLGPU(SDL_Window* p_window, HWND p_hwnd);
    virtual ~MESDLGPU();
    CString GetName();
    void Flip();
    bool SaveScreenshot(const char* p_path);
    MEDeviceTexture* UploadTexture(std::vector<MEImage*>& p_images, int p_levels, unsigned int* p_size);

private:
    bool CreateObjects();
    bool CreateTargets();
    void DestroyTexture(MEDeviceTexture* p_texture);
    SDL_GPUGraphicsPipeline* GetPipeline(const State& p_state);
    bool Upload(SDL_GPUCommandBuffer* p_commands);
    void Replay(SDL_GPUCommandBuffer* p_commands);

    SDL_GPUDevice* m_device;
    SDL_GPUShader* m_vertexShader;
    SDL_GPUShader* m_fragmentShader;
    SDL_GPUSampler* m_sampler;
    SDL_GPUSampler* m_sharpSampler; // for the enhanced game
    MEDeviceTexture* m_white;      // for faces without a texture
    SDL_GPUTexture* m_colorTarget; // the picture; Flip copies it to the window
    SDL_GPUTexture* m_sampleTarget; // with several samples a pixel, which go to the one above; or NULL
    SDL_GPUTexture* m_depthTarget;
    SDL_GPUTextureFormat m_depthFormat;
    SDL_GPUBuffer* m_vertexBuffer;
    SDL_GPUBuffer* m_indexBuffer;
    SDL_GPUTransferBuffer* m_transferBuffer;
    Uint32 m_vertexBytes; // the sizes of the three
    Uint32 m_indexBytes;
    Uint32 m_transferBytes;
    int m_madeWidth; // the size of the targets, and what they were made for
    int m_madeHeight;
    PortEdgesChoice m_madeEdges;
    int m_scale;     // how many times as large as the window
    SDL_GPUSampleCount m_samples;
    bool m_fresh;    // nothing was drawn on them yet

    std::map<int, SDL_GPUGraphicsPipeline*> m_pipelines; // by State::GetKey and m_samples
};

#endif // PORT_MESDLGPU_H
