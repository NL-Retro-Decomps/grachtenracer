/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mewebgl.h"

#include <GLES2/gl2ext.h>

#include <stddef.h>

#include "engine/meimage.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// shaders/face.vert and face.frag for WebGL 2. The differences: WebGL measures the depth
// from -1 and not from 0, and gives the rows of the picture from the bottom. Flip turns
// the picture, so that everything before it is the same as in the other renderer.
static const char g_vertexCode[] = R"(#version 300 es
uniform mat4 u_matrix;
uniform vec4 u_depthRow;
uniform vec4 u_fog;
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec4 a_colour;
layout(location = 2) in vec2 a_texCoord;
centroid out vec4 v_colour;
centroid out vec2 v_texCoord;
centroid out float v_clear;
void main()
{
    vec4 position = vec4(a_position, 1.0);
    gl_Position = u_matrix * position;
    gl_Position.y = -gl_Position.y;
    gl_Position.z = 2.0 * gl_Position.z - gl_Position.w;
    v_colour = a_colour.bgra;
    v_texCoord = a_texCoord;

    float distance = dot(u_depthRow, position);
    float clear = 1.0;
    if (u_fog.x == 1.0) {
        clear = (u_fog.z - distance) / max(u_fog.z - u_fog.y, 0.0001);
    }
    else if (u_fog.x == 2.0) {
        clear = exp(-distance * u_fog.w);
    }
    else if (u_fog.x == 3.0) {
        clear = exp(-distance * u_fog.w * distance * u_fog.w);
    }
    v_clear = clamp(clear, 0.0, 1.0);
}
)";

static const char g_fragmentCode[] = R"(#version 300 es
precision highp float;
uniform sampler2D u_texture;
uniform vec4 u_fogColour;
uniform float u_alphaTest;
centroid in vec4 v_colour;
centroid in vec2 v_texCoord;
centroid in float v_clear;
out vec4 o_colour;
void main()
{
    vec4 colour = texture(u_texture, v_texCoord) * v_colour;
    if (colour.a < u_alphaTest) {
        discard;
    }
    o_colour = vec4(mix(u_fogColour.rgb, colour.rgb, v_clear), colour.a);
}
)";

static GLuint ToGL(MEDeviceTexture* p_texture)
{
    return (GLuint) (uintptr_t) p_texture;
}

MEWebGL::MEWebGL(SDL_Window* p_window, HWND p_hwnd)
    : MEFrameAPI(p_window, p_hwnd), m_context(NULL), m_program(0), m_sampler(0), m_sharpSampler(0), m_white(NULL),
      m_target(0), m_colour(0), m_drawTarget(0), m_sampleColour(0), m_depth(0), m_madeWidth(0), m_madeHeight(0),
      m_madeEdges(PORT_EDGES_ORIGINAL), m_scale(1), m_vertexArray(0), m_vertexBuffer(0), m_indexBuffer(0)
{
    if (!CreateObjects()) {
        Fail("starting");
        return;
    }
    MEDebugPrint("WebGL: Drawing with %s.\n", (const char*) glGetString(GL_VERSION));
    Start();
}

MEWebGL::~MEWebGL()
{
    Shutdown();
    EndFrame();
    // The rest goes with it.
    SDL_GL_DestroyContext(m_context);
}

CString MEWebGL::GetName()
{
    return "WebGL";
}

static GLuint CompileShader(GLenum p_type, const char* p_code)
{
    GLuint shader = glCreateShader(p_type);
    glShaderSource(shader, 1, &p_code, NULL);
    glCompileShader(shader);
    GLint compiled = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        char text[512] = "";
        glGetShaderInfoLog(shader, sizeof(text), NULL, text);
        SDL_SetError("%s", text);
        return 0;
    }
    return shader;
}

bool MEWebGL::CreateObjects()
{
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    // The picture is made in m_target, so the page's own needs nothing.
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    m_context = SDL_GL_CreateContext(m_window);
    if (!m_context) {
        return false;
    }

    GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, g_vertexCode);
    GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, g_fragmentCode);
    if (!vertexShader || !fragmentShader) {
        return false;
    }
    m_program = glCreateProgram();
    glAttachShader(m_program, vertexShader);
    glAttachShader(m_program, fragmentShader);
    glLinkProgram(m_program);
    GLint linked = 0;
    glGetProgramiv(m_program, GL_LINK_STATUS, &linked);
    if (!linked) {
        SDL_SetError("the shaders don't fit together");
        return false;
    }
    m_matrix = glGetUniformLocation(m_program, "u_matrix");
    m_depthRow = glGetUniformLocation(m_program, "u_depthRow");
    m_fog = glGetUniformLocation(m_program, "u_fog");
    m_fogColour = glGetUniformLocation(m_program, "u_fogColour");
    m_alphaTest = glGetUniformLocation(m_program, "u_alphaTest");

    // As MED3D::SetDefaultStates: linear in and between the levels, repeated.
    GLuint* samplers[] = {&m_sampler, &m_sharpSampler};
    for (GLuint* sampler : samplers) {
        glGenSamplers(1, sampler);
        glSamplerParameteri(*sampler, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glSamplerParameteri(*sampler, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glSamplerParameteri(*sampler, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glSamplerParameteri(*sampler, GL_TEXTURE_WRAP_T, GL_REPEAT);
    }
    // Without the extension the textures stay as they are.
    if (SDL_GL_ExtensionSupported("GL_EXT_texture_filter_anisotropic")) {
        GLfloat most = 1.0f;
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &most);
        glSamplerParameterf(m_sharpSampler, GL_TEXTURE_MAX_ANISOTROPY_EXT, SDL_min(most, 16.0f));
    }

    MEColor* white = new MEColor[1]; // the image deletes it
    white[0] = MEColor(0xff, 0xff, 0xff);
    MEImage image(1, 1, white, false);
    std::vector<MEImage*> images(1, &image);
    unsigned int size;
    m_white = UploadTexture(images, 1, &size);

    glGenVertexArrays(1, &m_vertexArray);
    glGenBuffers(1, &m_vertexBuffer);
    glGenBuffers(1, &m_indexBuffer);
    glBindVertexArray(m_vertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_indexBuffer);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(MEVertex), (void*) offsetof(MEVertex, m_position));
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(MEVertex), (void*) offsetof(MEVertex, m_color));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(MEVertex), (void*) offsetof(MEVertex, m_texCoord));
    return CreateTargets();
}

bool MEWebGL::CreateTargets()
{
    PortEdgesChoice edges = PortGetEdges();
    if (m_target && m_madeWidth == m_targetWidth * m_scale && m_madeHeight == m_targetHeight * m_scale && m_madeEdges == edges) {
        return true;
    }
    if (m_drawTarget != m_target) {
        glDeleteFramebuffers(1, &m_drawTarget);
        glDeleteRenderbuffers(1, &m_sampleColour);
        m_sampleColour = 0;
    }
    glDeleteFramebuffers(1, &m_target);
    glDeleteTextures(1, &m_colour);
    glDeleteRenderbuffers(1, &m_depth);

    ChooseSamples(edges, &m_scale);
    m_madeEdges = edges;
    m_madeWidth = m_targetWidth * m_scale;
    m_madeHeight = m_targetHeight * m_scale;
    GLsizei samples = edges != PORT_EDGES_ORIGINAL ? 4 : 0; // WebGL 2 always has four
    glGenTextures(1, &m_colour);
    glBindTexture(GL_TEXTURE_2D, m_colour);
    glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, m_madeWidth, m_madeHeight);
    glGenFramebuffers(1, &m_target);
    glBindFramebuffer(GL_FRAMEBUFFER, m_target);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_colour, 0);
    m_drawTarget = m_target;
    if (samples) {
        glGenFramebuffers(1, &m_drawTarget);
        glBindFramebuffer(GL_FRAMEBUFFER, m_drawTarget);
        glGenRenderbuffers(1, &m_sampleColour);
        glBindRenderbuffer(GL_RENDERBUFFER, m_sampleColour);
        glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_RGBA8, m_madeWidth, m_madeHeight);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, m_sampleColour);
    }
    glGenRenderbuffers(1, &m_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_depth);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, samples, GL_DEPTH_COMPONENT32F, m_madeWidth, m_madeHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        return SDL_SetError("no picture of %d by %d", m_madeWidth, m_madeHeight);
    }
    return true;
}

void MEWebGL::DestroyTexture(MEDeviceTexture* p_texture)
{
    GLuint texture = ToGL(p_texture);
    glDeleteTextures(1, &texture);
}

MEDeviceTexture* MEWebGL::UploadTexture(std::vector<MEImage*>& p_images, int p_levels, unsigned int* p_size)
{
    int count = 0;
    for (int i = 0; i < p_levels; i++) {
        count += p_images[i]->m_width * p_images[i]->m_height;
    }
    *p_size = count * sizeof(MEColor);
    std::vector<MEColor> pixels(count);
    CopyPixels(p_images, p_levels, pixels.begin());
    for (int i = 0; i < count; i++) { // WebGL has no format with blue first
        std::swap(pixels[i].m_red, pixels[i].m_blue);
    }

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexStorage2D(GL_TEXTURE_2D, p_levels, GL_RGBA8, p_images[0]->m_width, p_images[0]->m_height);
    const MEColor* level = pixels.begin();
    for (int i = 0; i < p_levels; i++) {
        glTexSubImage2D(GL_TEXTURE_2D, i, 0, 0, p_images[i]->m_width, p_images[i]->m_height, GL_RGBA, GL_UNSIGNED_BYTE, level);
        level += p_images[i]->m_width * p_images[i]->m_height;
    }
    return (MEDeviceTexture*) (uintptr_t) texture;
}

// The same choices as MESDLGPU::GetPipeline.
void MEWebGL::SetState(const State& p_state)
{
    if (p_state.m_blendMode == 0) {
        glDisable(GL_BLEND);
    }
    else {
        glEnable(GL_BLEND);
        // The picture itself stays opaque.
        switch (p_state.m_blendMode) {
        case 1: // add
            glBlendFuncSeparate(GL_ONE, GL_ONE, GL_ZERO, GL_ONE);
            break;
        case 2: // darken
            glBlendFuncSeparate(GL_ZERO, GL_ONE_MINUS_SRC_COLOR, GL_ZERO, GL_ONE);
            break;
        default:
            glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
            break;
        }
    }
    glColorMask(p_state.m_colour, p_state.m_colour, p_state.m_colour, GL_FALSE);
    glDepthFunc(p_state.m_depthTest ? GL_LEQUAL : GL_ALWAYS);
    glDepthMask(p_state.m_depthWrite);
    if (p_state.m_cullMode == 0) {
        glDisable(GL_CULL_FACE);
    }
    else {
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        // The other way around than in SDL_GPU, because the picture is made upside down.
        glFrontFace(p_state.m_cullMode == 2 ? GL_CW : GL_CCW);
    }
}

void MEWebGL::Flip()
{
    if (!m_ok) {
        return;
    }
    if (!CreateTargets()) { // the player can have changed the settings
        Fail("changing the picture");
        return;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, m_drawTarget);
    glEnable(GL_DEPTH_TEST);
    const Command* command = m_commands.begin();
    // Clear drops what came before it, so it can only be the first command.
    if (command != m_commands.end() && command->m_clear) {
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glDepthMask(GL_TRUE);
        glClearColor(command->m_clearColour.r, command->m_clearColour.g, command->m_clearColour.b, 1.0f);
        glClearDepthf(1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        command++;
    }

    if (command != m_commands.end()) {
        m_indices.clear();
        m_indices.reserve(m_frameIndices.size());
        for (const Command* draw = command; draw != m_commands.end(); draw++) {
            for (int i = 0; i < draw->m_indexCount; i++) {
                m_indices.push_back(draw->m_firstVertex + m_frameIndices[draw->m_firstIndex + i]);
            }
        }
        glBindVertexArray(m_vertexArray);
        glBindBuffer(GL_ARRAY_BUFFER, m_vertexBuffer);
        glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(MEVertex), m_vertices.begin(), GL_STREAM_DRAW);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(Uint32), m_indices.begin(), GL_STREAM_DRAW);
        glUseProgram(m_program);
        glActiveTexture(GL_TEXTURE0);
        glBindSampler(0, PortGetTextures() == PORT_TEXTURES_SHARP ? m_sharpSampler : m_sampler);
    }
    // Every call of WebGL is slow, so only what is different from the last draw is set, and
    // draws that differ in nothing go together.
    const Command* last = NULL;
    while (command != m_commands.end()) {
        if (!last || command->m_state.GetKey() != last->m_state.GetKey()) {
            SetState(command->m_state);
        }
        if (!last || command->m_texture != last->m_texture) {
            glBindTexture(GL_TEXTURE_2D, ToGL(command->m_texture ? command->m_texture : m_white));
        }
        if (!last || memcmp(&command->m_viewport, &last->m_viewport, sizeof(SDL_FRect)) != 0) {
            // From the top in both, as the picture is upside down.
            const SDL_FRect& viewport = command->m_viewport;
            glViewport((GLint) (viewport.x * m_scale), (GLint) (viewport.y * m_scale), (GLsizei) (viewport.w * m_scale),
                       (GLsizei) (viewport.h * m_scale));
        }
        const VertexUniforms& vertex = command->m_vertexUniforms;
        if (!last || memcmp(&vertex, &last->m_vertexUniforms, sizeof(vertex)) != 0) {
            glUniformMatrix4fv(m_matrix, 1, GL_FALSE, vertex.m_matrix);
            glUniform4fv(m_depthRow, 1, vertex.m_depthRow);
            glUniform4fv(m_fog, 1, vertex.m_fog);
        }
        const FragmentUniforms& fragment = command->m_fragmentUniforms;
        if (!last || memcmp(&fragment, &last->m_fragmentUniforms, sizeof(fragment)) != 0) {
            glUniform4fv(m_fogColour, 1, fragment.m_fogColour);
            glUniform1f(m_alphaTest, fragment.m_alphaTest);
        }
        last = command;
        int count = 0;
        do {
            count += command->m_indexCount;
            command++;
        } while (command != m_commands.end() && command->m_state.GetKey() == last->m_state.GetKey()
                 && command->m_texture == last->m_texture
                 && memcmp(&command->m_viewport, &last->m_viewport, sizeof(SDL_FRect)) == 0
                 && memcmp(&command->m_vertexUniforms, &vertex, sizeof(vertex)) == 0
                 && memcmp(&command->m_fragmentUniforms, &fragment, sizeof(fragment)) == 0);
        glDrawElements(last->m_state.m_lines ? GL_LINES : GL_TRIANGLES, count, GL_UNSIGNED_INT,
                       (void*) (last->m_firstIndex * sizeof(Uint32)));
    }

    if (m_drawTarget != m_target) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, m_drawTarget);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_target);
        glBlitFramebuffer(0, 0, m_madeWidth, m_madeHeight, 0, 0, m_madeWidth, m_madeHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
    int width = 0;
    int height = 0;
    SDL_GetWindowSizeInPixels(m_window, &width, &height);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, m_target);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glBlitFramebuffer(0, 0, m_madeWidth, m_madeHeight, 0, height, width, 0, GL_COLOR_BUFFER_BIT, GL_LINEAR);
    SDL_GL_SwapWindow(m_window);
    EndFrame();
}

bool MEWebGL::SaveScreenshot(const char* p_path)
{
    if (!m_ok) {
        return false;
    }
    SDL_Surface* surface = SDL_CreateSurface(m_madeWidth, m_madeHeight, SDL_PIXELFORMAT_RGBA32);
    if (!surface) {
        return false;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, m_target);
    glReadPixels(0, 0, m_madeWidth, m_madeHeight, GL_RGBA, GL_UNSIGNED_BYTE, surface->pixels);
    bool saved = SDL_SaveBMP(surface, p_path);
    SDL_DestroySurface(surface);
    return saved;
}

MEFrameAPI* MakeRenderer(SDL_Window* p_window, HWND p_hwnd)
{
    return new MEWebGL(p_window, p_hwnd);
}
