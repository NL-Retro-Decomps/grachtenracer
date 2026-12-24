#include "mesdlgpu.h"

#include <stddef.h>

#include "engine/meimage.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"
#include "shaders/shaders.h"

static const SDL_GPUTextureFormat g_colourFormat = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;

MESDLGPUTexture::~MESDLGPUTexture()
{
    // Without a 3D API the device is gone, and the textures with it.
    if (g_3dAPI == m_api) {
        m_api->ReleaseTexture(m_texture);
    }
}

bool MESDLGPUTexture::Create(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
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

MESDLGPU::MESDLGPU(SDL_Window* p_window, HWND p_hwnd)
    : ME3DAPI(p_hwnd, 0, 0, true, 32), m_window(p_window), m_device(NULL), m_vertexShader(NULL), m_fragmentShader(NULL),
      m_sampler(NULL), m_white(NULL), m_colorTarget(NULL), m_depthTarget(NULL),
      m_depthFormat(SDL_GPU_TEXTUREFORMAT_D32_FLOAT), m_targetWidth(0), m_targetHeight(0), m_wide(true), m_vertexBuffer(NULL),
      m_indexBuffer(NULL), m_transferBuffer(NULL), m_vertexBytes(0), m_indexBytes(0), m_transferBytes(0), m_texture(NULL),
      m_alphaTest(0.0f), m_faceFog(0)
{
    m_state.m_lines = false;
    m_state.m_depthTest = true;
    m_state.m_depthWrite = true;
    m_state.m_colour = true;
    m_state.m_blendMode = 0;
    m_state.m_cullMode = 1;
    m_maxTextureWidth = 2048;
    m_maxTextureHeight = 2048;
    if (!CreateObjects()) {
        Fail("starting");
        return;
    }
    MEDebugPrint("SDLGPU: Drawing with %s.\n", SDL_GetGPUDeviceDriver(m_device));
    Initialize();
}

MESDLGPU::~MESDLGPU()
{
    Shutdown();
    if (m_device) {
        SDL_WaitForGPUIdle(m_device);
        EndFrame();
        for (std::map<int, SDL_GPUGraphicsPipeline*>::iterator it = m_pipelines.begin(); it != m_pipelines.end(); ++it) {
            SDL_ReleaseGPUGraphicsPipeline(m_device, it->second);
        }
        SDL_ReleaseGPUShader(m_device, m_vertexShader);
        SDL_ReleaseGPUShader(m_device, m_fragmentShader);
        SDL_ReleaseGPUSampler(m_device, m_sampler);
        SDL_ReleaseGPUTexture(m_device, m_white);
        SDL_ReleaseGPUTexture(m_device, m_colorTarget);
        SDL_ReleaseGPUTexture(m_device, m_depthTarget);
        SDL_ReleaseGPUBuffer(m_device, m_vertexBuffer);
        SDL_ReleaseGPUBuffer(m_device, m_indexBuffer);
        SDL_ReleaseGPUTransferBuffer(m_device, m_transferBuffer);
        SDL_ReleaseWindowFromGPUDevice(m_device, m_window);
        SDL_DestroyGPUDevice(m_device);
    }
}

void MESDLGPU::Fail(const char* p_where)
{
    MEDebugPrint("SDLGPU: Error in %s: %s\n", p_where, SDL_GetError());
    m_ok = false;
}

CString MESDLGPU::GetName()
{
    return "SDL_GPU";
}

static SDL_GPUShader* CreateShader(SDL_GPUDevice* p_device, SDL_GPUShaderStage p_stage, const uint32_t* p_code, size_t p_size, int p_samplers)
{
    SDL_GPUShaderCreateInfo info = {};
    info.code = (const Uint8*) p_code;
    info.code_size = p_size;
    info.entrypoint = "main";
    info.format = SDL_GPU_SHADERFORMAT_SPIRV;
    info.stage = p_stage;
    info.num_samplers = p_samplers;
    info.num_uniform_buffers = 1;
    return SDL_CreateGPUShader(p_device, &info);
}

bool MESDLGPU::CreateObjects()
{
    m_device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
    if (!m_device || !SDL_ClaimWindowForGPUDevice(m_device, m_window)) {
        return false;
    }
    m_vertexShader = CreateShader(m_device, SDL_GPU_SHADERSTAGE_VERTEX, g_face_vert, sizeof(g_face_vert), 0);
    m_fragmentShader = CreateShader(m_device, SDL_GPU_SHADERSTAGE_FRAGMENT, g_face_frag, sizeof(g_face_frag), 1);
    if (!m_vertexShader || !m_fragmentShader) {
        return false;
    }

    // As MED3D::SetDefaultStates: linear in and between the levels, repeated.
    SDL_GPUSamplerCreateInfo sampler = {};
    sampler.min_filter = SDL_GPU_FILTER_LINEAR;
    sampler.mag_filter = SDL_GPU_FILTER_LINEAR;
    sampler.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR;
    sampler.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    sampler.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    sampler.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    sampler.max_lod = 1000.0f;
    m_sampler = SDL_CreateGPUSampler(m_device, &sampler);

    MEColor* white = new MEColor[1]; // the image deletes it
    white[0] = MEColor(0xff, 0xff, 0xff);
    MEImage image(1, 1, white, false);
    std::vector<MEImage*> images(1, &image);
    unsigned int size;
    m_white = UploadTexture(images, 1, &size);

    // Every device has one of the two.
    if (!SDL_GPUTextureSupportsFormat(m_device, m_depthFormat, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)) {
        m_depthFormat = SDL_GPU_TEXTUREFORMAT_D24_UNORM;
    }
    return m_sampler && m_white && CreateTargets(m_targetWidth, m_targetHeight);
}

// The colour and depth textures of a frame, as large as the window.
bool MESDLGPU::CreateTargets(int p_width, int p_height)
{
    int width = SDL_max(p_width, 1);
    int height = SDL_max(p_height, 1);
    if (m_colorTarget && width == m_targetWidth && height == m_targetHeight) {
        return true;
    }
    SDL_ReleaseGPUTexture(m_device, m_colorTarget);
    SDL_ReleaseGPUTexture(m_device, m_depthTarget);

    SDL_GPUTextureCreateInfo info = {};
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = g_colourFormat;
    info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = width;
    info.height = height;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    m_colorTarget = SDL_CreateGPUTexture(m_device, &info);
    info.format = m_depthFormat;
    info.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    m_depthTarget = SDL_CreateGPUTexture(m_device, &info);
    m_targetWidth = width;
    m_targetHeight = height;
    return m_colorTarget && m_depthTarget;
}

void MESDLGPU::UpdateSize()
{
    ME3DAPI::UpdateSize();
    if (m_device && !CreateTargets(m_width, m_height)) {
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

void MESDLGPU::SetWide(bool p_wide)
{
    if (p_wide != m_wide) {
        m_wide = p_wide;
        UpdateSideSpace();
    }
}

void MESDLGPU::UpdateSideSpace()
{
    PortSetSideSpace(m_wide && m_width > 0 ? (float) (m_targetWidth - m_width) / (2 * m_width) : 0.0f);
    if (m_device) {
        Clear(g_colorBlack); // beside the menus nothing else is drawn
    }
}

METexture* MESDLGPU::CreateTexture()
{
    return new MESDLGPUTexture(this);
}

SDL_GPUTexture* MESDLGPU::UploadTexture(std::vector<MEImage*>& p_images, int p_levels, unsigned int* p_size)
{
    Uint32 size = 0;
    for (int i = 0; i < p_levels; i++) {
        size += p_images[i]->m_width * p_images[i]->m_height * sizeof(MEColor);
    }
    *p_size = size;

    SDL_GPUTextureCreateInfo info = {};
    info.type = SDL_GPU_TEXTURETYPE_2D;
    info.format = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM; // the byte order of MEColor
    info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = p_images[0]->m_width;
    info.height = p_images[0]->m_height;
    info.layer_count_or_depth = 1;
    info.num_levels = p_levels;
    SDL_GPUTexture* texture = SDL_CreateGPUTexture(m_device, &info);
    SDL_GPUTransferBufferCreateInfo transferInfo = {};
    transferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    transferInfo.size = size;
    SDL_GPUTransferBuffer* transfer = SDL_CreateGPUTransferBuffer(m_device, &transferInfo);
    MEColor* pixels = transfer ? (MEColor*) SDL_MapGPUTransferBuffer(m_device, transfer, false) : NULL;
    SDL_GPUCommandBuffer* commands = pixels && texture ? SDL_AcquireGPUCommandBuffer(m_device) : NULL;
    if (!commands) {
        MEDebugPrint("SDLGPU: Unable to make a texture: %s\n", SDL_GetError());
        SDL_ReleaseGPUTransferBuffer(m_device, transfer);
        SDL_ReleaseGPUTexture(m_device, texture);
        return NULL;
    }

    int count = 0;
    for (int i = 0; i < p_levels; i++) {
        const MEImage* image = p_images[i];
        for (int j = 0; j < image->m_width * image->m_height; j++) {
            pixels[count++] = image->m_pixels ? image->m_pixels[j] : image->m_palette[image->m_indices[j]];
        }
    }
    // Only an image with alpha is see-through.
    if (!p_images[0]->m_hasAlpha) {
        for (int i = 0; i < count; i++) {
            pixels[i].m_alpha = 0xff;
        }
    }
    SDL_UnmapGPUTransferBuffer(m_device, transfer);

    SDL_GPUCopyPass* pass = SDL_BeginGPUCopyPass(commands);
    Uint32 offset = 0;
    for (int i = 0; i < p_levels; i++) {
        SDL_GPUTextureTransferInfo source = {};
        source.transfer_buffer = transfer;
        source.offset = offset;
        SDL_GPUTextureRegion dest = {};
        dest.texture = texture;
        dest.mip_level = i;
        dest.w = p_images[i]->m_width;
        dest.h = p_images[i]->m_height;
        dest.d = 1;
        SDL_UploadToGPUTexture(pass, &source, &dest, false);
        offset += dest.w * dest.h * sizeof(MEColor);
    }
    SDL_EndGPUCopyPass(pass);
    SDL_SubmitGPUCommandBuffer(commands);
    SDL_ReleaseGPUTransferBuffer(m_device, transfer);
    return texture;
}

void MESDLGPU::ReleaseTexture(SDL_GPUTexture* p_texture)
{
    if (p_texture) {
        if (m_texture == p_texture) {
            m_texture = NULL;
        }
        m_released.push_back(p_texture);
    }
}

MEVertexBuffer* MESDLGPU::CreateVertexBuffer(int p_count)
{
    return new MEDefVertexBuffer(p_count);
}

HDC MESDLGPU::GetDC()
{
    return NULL;
}

void MESDLGPU::SetViewport(const RECT* p_viewport)
{
    // The base draws its queue first, in the old viewport.
    ME3DAPI::SetViewport(p_viewport);
}

void MESDLGPU::SetPerspective(float p_near, float p_far, float p_fovX)
{
    ME3DAPI::SetPerspective(p_near, p_far, p_fovX);
    WidenClipPlanes();
}

void MESDLGPU::SetOrthographic(float p_near, float p_far, float p_halfWidth)
{
    ME3DAPI::SetOrthographic(p_near, p_far, p_halfWidth);
    WidenClipPlanes();
}

// What is only beside the 4 by 3 screen has to be drawn too.
void MESDLGPU::WidenClipPlanes()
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

void MESDLGPU::SetDepthMode(bool p_test, bool p_write)
{
    m_state.m_depthTest = p_test;
    m_state.m_depthWrite = p_write;
}

void MESDLGPU::SetBlendMode(int p_mode)
{
    m_state.m_blendMode = p_mode;
}

void MESDLGPU::SetAlphaTest(bool p_on, float p_ref)
{
    m_alphaTest = p_on ? SDL_clamp(p_ref, 0.0f, 1.0f) : 0.0f;
}

void MESDLGPU::SetCullMode(int p_mode)
{
    m_state.m_cullMode = p_mode;
}

void MESDLGPU::SetTexture(METexture* p_texture)
{
    m_texture = p_texture ? static_cast<MESDLGPUTexture*>(p_texture)->m_texture : NULL;
}

void MESDLGPU::ApplyFog(const MEFog& p_fog)
{
    m_faceFog = p_fog;
}

void MESDLGPU::Clear(const MEColor& p_color)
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

void MESDLGPU::ClearViewport(const MEColor& p_color)
{
    FillViewport(p_color, true);
}

void MESDLGPU::ClearDepth()
{
    FillViewport(g_colorBlack, false);
}

// Clears the viewport by drawing two triangles at the far end of the depth buffer.
void MESDLGPU::FillViewport(const MEColor& p_color, bool p_colour)
{
    static const WORD indices[6] = {0, 1, 2, 0, 2, 3};
    MEVertex corners[4];
    for (int i = 0; i < 4; i++) {
        corners[i].m_position = MEVector3(i == 1 || i == 2 ? 1.0f : -1.0f, i >= 2 ? 1.0f : -1.0f, 1.0f);
        corners[i].m_color = p_color;
    }
    PipelineState state = {};
    state.m_depthWrite = true;
    state.m_colour = p_colour;

    SDL_GPUTexture* texture = m_texture;
    float alphaTest = m_alphaTest;
    m_texture = NULL;
    m_alphaTest = 0.0f;
    Draw(state, corners, 4, indices, 6);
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

void MESDLGPU::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    PipelineState state = m_state;
    state.m_lines = true;
    Draw(state, p_buffer->m_vertices + p_firstVertex, p_vertexCount, p_list->m_indices + p_firstIndex, p_indexCount);
}

void MESDLGPU::DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    Draw(m_state, p_buffer->m_vertices + p_firstVertex, p_vertexCount, p_list->m_indices + p_firstIndex, p_indexCount);
}

// Adds a draw to the frame. The indices count from the first vertex.
void MESDLGPU::Draw(const PipelineState& p_state, const MEVertex* p_vertices, int p_vertexCount, const WORD* p_indices, int p_indexCount)
{
    float width = m_viewport.right - m_viewport.left;
    float height = m_viewport.bottom - m_viewport.top;
    if (!m_ok || p_vertexCount <= 0 || p_indexCount <= 0 || width <= 0.0f || height <= 0.0f) {
        return;
    }
    Command command = {};
    command.m_pipeline = GetPipeline(p_state);
    if (!command.m_pipeline) {
        return;
    }
    command.m_texture = m_texture ? m_texture : m_white;
    // A wide picture has the 4 by 3 one in its middle.
    float side = width * PortSideSpace();
    command.m_viewport.x = (m_targetWidth - m_width) / 2 + m_viewport.left - side;
    command.m_viewport.y = (m_targetHeight - m_height) / 2 + m_viewport.top;
    command.m_viewport.w = width + 2.0f * side;
    command.m_viewport.h = height;
    command.m_viewport.max_depth = 1.0f;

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

SDL_GPUGraphicsPipeline* MESDLGPU::GetPipeline(const PipelineState& p_state)
{
    std::map<int, SDL_GPUGraphicsPipeline*>::iterator found = m_pipelines.find(p_state.GetKey());
    if (found != m_pipelines.end()) {
        return found->second;
    }

    SDL_GPUVertexBufferDescription buffer = {};
    buffer.pitch = sizeof(MEVertex);
    SDL_GPUVertexAttribute attributes[3] = {};
    attributes[0].location = 0;
    attributes[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    attributes[0].offset = offsetof(MEVertex, m_position);
    attributes[1].location = 1;
    attributes[1].format = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM;
    attributes[1].offset = offsetof(MEVertex, m_color);
    attributes[2].location = 2;
    attributes[2].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
    attributes[2].offset = offsetof(MEVertex, m_texCoord);

    SDL_GPUColorTargetDescription target = {};
    target.format = g_colourFormat;
    SDL_GPUColorTargetBlendState& blend = target.blend_state;
    blend.enable_blend = p_state.m_blendMode != 0;
    blend.color_blend_op = SDL_GPU_BLENDOP_ADD;
    blend.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    switch (p_state.m_blendMode) {
    case 1: // add
        blend.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        blend.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        break;
    case 2: // darken
        blend.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
        blend.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR;
        break;
    default:
        blend.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
        blend.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        break;
    }
    // The picture itself stays opaque.
    blend.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    blend.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    blend.enable_color_write_mask = true;
    blend.color_write_mask = p_state.m_colour
        ? SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B : 0;

    SDL_GPUGraphicsPipelineCreateInfo info = {};
    info.vertex_shader = m_vertexShader;
    info.fragment_shader = m_fragmentShader;
    info.vertex_input_state.vertex_buffer_descriptions = &buffer;
    info.vertex_input_state.num_vertex_buffers = 1;
    info.vertex_input_state.vertex_attributes = attributes;
    info.vertex_input_state.num_vertex_attributes = 3;
    info.primitive_type = p_state.m_lines ? SDL_GPU_PRIMITIVETYPE_LINELIST : SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.cull_mode = p_state.m_cullMode ? SDL_GPU_CULLMODE_BACK : SDL_GPU_CULLMODE_NONE;
    info.rasterizer_state.front_face =
        p_state.m_cullMode == 2 ? SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE : SDL_GPU_FRONTFACE_CLOCKWISE;
    info.rasterizer_state.enable_depth_clip = true;
    info.depth_stencil_state.enable_depth_test = true; // without a test nothing is written either
    info.depth_stencil_state.compare_op = p_state.m_depthTest ? SDL_GPU_COMPAREOP_LESS_OR_EQUAL : SDL_GPU_COMPAREOP_ALWAYS;
    info.depth_stencil_state.enable_depth_write = p_state.m_depthWrite;
    info.target_info.color_target_descriptions = &target;
    info.target_info.num_color_targets = 1;
    info.target_info.depth_stencil_format = m_depthFormat;
    info.target_info.has_depth_stencil_target = true;

    SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(m_device, &info);
    if (!pipeline) {
        Fail("making a pipeline");
        return NULL;
    }
    m_pipelines[p_state.GetKey()] = pipeline;
    return pipeline;
}

// Puts the frame's vertices and indices in the buffers, which grow when they
// are too small.
bool MESDLGPU::Upload(SDL_GPUCommandBuffer* p_commands)
{
    Uint32 vertexBytes = m_vertices.size() * sizeof(MEVertex);
    Uint32 indexBytes = m_frameIndices.size() * sizeof(WORD);
    if (vertexBytes == 0) {
        return true;
    }
    if (vertexBytes > m_vertexBytes) {
        SDL_ReleaseGPUBuffer(m_device, m_vertexBuffer);
        SDL_GPUBufferCreateInfo info = {};
        info.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        info.size = m_vertexBytes = vertexBytes * 2;
        m_vertexBuffer = SDL_CreateGPUBuffer(m_device, &info);
    }
    if (indexBytes > m_indexBytes) {
        SDL_ReleaseGPUBuffer(m_device, m_indexBuffer);
        SDL_GPUBufferCreateInfo info = {};
        info.usage = SDL_GPU_BUFFERUSAGE_INDEX;
        info.size = m_indexBytes = indexBytes * 2;
        m_indexBuffer = SDL_CreateGPUBuffer(m_device, &info);
    }
    if (vertexBytes + indexBytes > m_transferBytes) {
        SDL_ReleaseGPUTransferBuffer(m_device, m_transferBuffer);
        SDL_GPUTransferBufferCreateInfo info = {};
        info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        info.size = m_transferBytes = (vertexBytes + indexBytes) * 2;
        m_transferBuffer = SDL_CreateGPUTransferBuffer(m_device, &info);
    }
    if (!m_vertexBuffer || !m_indexBuffer || !m_transferBuffer) {
        return false;
    }
    char* data = (char*) SDL_MapGPUTransferBuffer(m_device, m_transferBuffer, true);
    if (!data) {
        return false;
    }
    memcpy(data, (const void*) m_vertices.begin(), vertexBytes);
    memcpy(data + vertexBytes, m_frameIndices.begin(), indexBytes);
    SDL_UnmapGPUTransferBuffer(m_device, m_transferBuffer);

    SDL_GPUCopyPass* pass = SDL_BeginGPUCopyPass(p_commands);
    SDL_GPUTransferBufferLocation source = {};
    source.transfer_buffer = m_transferBuffer;
    SDL_GPUBufferRegion dest = {};
    dest.buffer = m_vertexBuffer;
    dest.size = vertexBytes;
    SDL_UploadToGPUBuffer(pass, &source, &dest, true);
    source.offset = vertexBytes;
    dest.buffer = m_indexBuffer;
    dest.size = indexBytes;
    SDL_UploadToGPUBuffer(pass, &source, &dest, true);
    SDL_EndGPUCopyPass(pass);
    return true;
}

void MESDLGPU::Replay(SDL_GPUCommandBuffer* p_commands)
{
    // Clear drops what came before it, so it can only be the first command.
    bool clear = !m_commands.empty() && m_commands[0].m_clear;
    SDL_GPUColorTargetInfo colour = {};
    colour.texture = m_colorTarget;
    colour.load_op = clear ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    colour.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPUDepthStencilTargetInfo depth = {};
    depth.texture = m_depthTarget;
    depth.clear_depth = 1.0f;
    depth.load_op = colour.load_op;
    depth.store_op = SDL_GPU_STOREOP_STORE;
    depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    if (clear) {
        colour.clear_color = m_commands[0].m_clearColour;
    }

    SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(p_commands, &colour, 1, &depth);
    if (m_vertices.size() > 0) {
        SDL_GPUBufferBinding vertices = {m_vertexBuffer, 0};
        SDL_BindGPUVertexBuffers(pass, 0, &vertices, 1);
        SDL_GPUBufferBinding indices = {m_indexBuffer, 0};
        SDL_BindGPUIndexBuffer(pass, &indices, SDL_GPU_INDEXELEMENTSIZE_16BIT);
    }
    for (const Command* command = m_commands.begin() + (clear ? 1 : 0); command != m_commands.end(); command++) {
        SDL_BindGPUGraphicsPipeline(pass, command->m_pipeline);
        SDL_SetGPUViewport(pass, &command->m_viewport);
        SDL_GPUTextureSamplerBinding texture = {command->m_texture, m_sampler};
        SDL_BindGPUFragmentSamplers(pass, 0, &texture, 1);
        SDL_PushGPUVertexUniformData(p_commands, 0, &command->m_vertexUniforms, sizeof(VertexUniforms));
        SDL_PushGPUFragmentUniformData(p_commands, 0, &command->m_fragmentUniforms, sizeof(FragmentUniforms));
        SDL_DrawGPUIndexedPrimitives(pass, command->m_indexCount, 1, command->m_firstIndex, command->m_firstVertex, 0);
    }
    SDL_EndGPURenderPass(pass);
}

void MESDLGPU::EndFrame()
{
    m_commands.clear();
    m_vertices.clear();
    m_frameIndices.clear();
    for (unsigned int i = 0; i < m_released.size(); i++) {
        SDL_ReleaseGPUTexture(m_device, m_released[i]);
    }
    m_released.clear();
}

void MESDLGPU::Flip()
{
    if (!m_ok) {
        return;
    }
    SDL_GPUCommandBuffer* commands = SDL_AcquireGPUCommandBuffer(m_device);
    if (!commands) {
        Fail("starting a frame");
        return;
    }
    if (!Upload(commands)) {
        SDL_CancelGPUCommandBuffer(commands);
        Fail("uploading a frame");
        return;
    }
    Replay(commands);

    // A minimized window has no picture to copy to.
    SDL_GPUTexture* screen = NULL;
    Uint32 width = 0;
    Uint32 height = 0;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(commands, m_window, &screen, &width, &height)) {
        Fail("getting the window's picture");
    }
    else if (screen) {
        SDL_GPUBlitInfo blit = {};
        blit.source.texture = m_colorTarget;
        blit.source.w = m_targetWidth;
        blit.source.h = m_targetHeight;
        blit.destination.texture = screen;
        blit.destination.w = width;
        blit.destination.h = height;
        blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
        blit.filter = SDL_GPU_FILTER_LINEAR;
        SDL_BlitGPUTexture(commands, &blit);
    }
    if (!SDL_SubmitGPUCommandBuffer(commands)) {
        Fail("showing a frame");
    }
    EndFrame();
}

bool MESDLGPU::SaveScreenshot(const char* p_path)
{
    if (!m_ok) {
        return false;
    }
    SDL_GPUTransferBufferCreateInfo info = {};
    info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    info.size = m_targetWidth * m_targetHeight * 4;
    SDL_GPUTransferBuffer* transfer = SDL_CreateGPUTransferBuffer(m_device, &info);
    SDL_GPUCommandBuffer* commands = transfer ? SDL_AcquireGPUCommandBuffer(m_device) : NULL;
    bool saved = false;
    if (commands) {
        SDL_GPUCopyPass* pass = SDL_BeginGPUCopyPass(commands);
        SDL_GPUTextureRegion source = {};
        source.texture = m_colorTarget;
        source.w = m_targetWidth;
        source.h = m_targetHeight;
        source.d = 1;
        SDL_GPUTextureTransferInfo dest = {};
        dest.transfer_buffer = transfer;
        SDL_DownloadFromGPUTexture(pass, &source, &dest);
        SDL_EndGPUCopyPass(pass);
        SDL_GPUFence* fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
        if (fence) {
            SDL_WaitForGPUFences(m_device, true, &fence, 1);
            SDL_ReleaseGPUFence(m_device, fence);
            void* pixels = SDL_MapGPUTransferBuffer(m_device, transfer, false);
            SDL_Surface* surface = pixels
                ? SDL_CreateSurfaceFrom(m_targetWidth, m_targetHeight, SDL_PIXELFORMAT_RGBA32, pixels, m_targetWidth * 4) : NULL;
            saved = surface && SDL_SaveBMP(surface, p_path);
            SDL_DestroySurface(surface);
            SDL_UnmapGPUTransferBuffer(m_device, transfer);
        }
    }
    SDL_ReleaseGPUTransferBuffer(m_device, transfer);
    return saved;
}
