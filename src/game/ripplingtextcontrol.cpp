/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "ripplingtextcontrol.h"

#include "engine/me3dapi.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "game.h"

DECOMP_SIZE_ASSERT(CRipplingTextControl, 0xb8)

// FUNCTION: GRACHTEN 0x0044cea0
CRipplingTextControl::CRipplingTextControl() : m_startTime(g_game->m_time - 7000)
{
}

// FUNCTION: GRACHTEN 0x0044cef0
CString CRipplingTextControl::GetName()
{
    return "CRipplingTextControl";
}

// FUNCTION: GRACHTEN 0x0044cf40
CRipplingTextControl::~CRipplingTextControl()
{
}

// GLOBAL: GRACHTEN 0x004ed84c
static const float g_rippleTextHeight = 0.04f; // name guessed
// GLOBAL: GRACHTEN 0x004ed850
static const float g_rippleTextWidth = 0.05f; // name guessed
// GLOBAL: GRACHTEN 0x004ed854
static const float g_rippleTextStretch = 0.002f; // name guessed

// This extra inline level leaves the call to the scalar deleting destructor
// (0x0044d850) in the loop. A direct clear() inlines it down to Clear().
// name guessed
static inline void ClearLines(std::vector<MERefPtr<MEControl> >& p_lines)
{
    p_lines.clear();
}

// Split the text into lines and give each one a text control. name guessed
// FUNCTION: GRACHTEN 0x0044d010
void CRipplingTextControl::SetText(const char* p_text)
{
    ClearLines(m_lines);
    char* text = strdup(p_text); // name guessed
    char* line = text;           // name guessed
    char* next;                  // name guessed
    do {
        next = strchr(line, '\n');
        if (next) {
            *next = '\0';
            next++;
        }
        METextControl* control = new METextControl(
            0.0f, 0.0f, g_rippleTextHeight, g_rippleTextWidth, g_rippleTextStretch, CString(line), g_colorWhite,
            "Media\\textures\\Font_Shadow.bmp", true, false, 3
        ); // name guessed
        MERefPtr<MEControl> ref(control); // name guessed
        m_lines.push_back(ref);
    } while (line = next);
    free(text);
    m_startTime = g_game->m_time;
}

// FUNCTION: GRACHTEN 0x0044d190
void CRipplingTextControl::SetLogo(const char* p_image, const char* p_alpha)
{
    MEMaterial material; // name guessed
    material.m_textureFilename = p_image;
    material.m_alphaFilename = p_alpha ? p_alpha : "";
    material.m_depthTest = false;
    material.m_depthWrite = false;
    material.m_skipLevels = 0;
    material.m_disableFog = true;
    material.m_textureEffect = p_alpha ? 7 : 1;
    m_logo = MELoadMaterial(material);
}

// FUNCTION: GRACHTEN 0x0044d2a0
bool CRipplingTextControl::IsDone() // name guessed
{
    return g_game->m_time - m_startTime >= 7000;
}

// The wave's shape: the offsets of the two ends, the spread of the children
// and the ends of its width and stretch. names guessed
// GLOBAL: GRACHTEN 0x004ed840
static const float g_rippleOffsetY = 0.5f;
// GLOBAL: GRACHTEN 0x004ed844
static const float g_rippleOffsetX = 0.8f;
// GLOBAL: GRACHTEN 0x004ed858
static const float g_rippleSpread = 0.03f;
// GLOBAL: GRACHTEN 0x004ed85c
static const float g_rippleMinWidth = 0.002f;
// GLOBAL: GRACHTEN 0x004ed860
static const float g_rippleMaxWidth = 0.1f;
// GLOBAL: GRACHTEN 0x004ed864
static const float g_rippleMinStretch = 0.01f;
// GLOBAL: GRACHTEN 0x004ed868
static const float g_rippleMaxStretch = 1.0f;

// Ripples the children: each gets a transform waved by the game time and the
// time since it was made, the children farther along spread over 0.03 each,
// and slot 0x08 is run on them. names guessed
// FUNCTION: GRACHTEN 0x0044d2c0
void CRipplingTextControl::Update()
{
    int now = g_game->m_time;                    // name guessed: milliseconds of game time
    int elapsed = ((now - (int) m_startTime) % 7000); // name guessed: milliseconds into the seven seconds
    int index = 0;                               // name guessed
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_lines.begin(); it != m_lines.end(); it++, index++) {
        METransform matrix; // name guessed
        float phase = (index * 0.3f + now * 0.001f) * 5.0f; // name guessed
        float fade;                                  // name guessed
        if (1000 > elapsed) {
            fade = (1000 - elapsed) * 0.001f;
        }
        else if (elapsed < 6000) {
            fade = 0.0f;
        }
        else {
            fade = (elapsed - 6000) * 0.001f;
        }
        float scale = g_rippleMinWidth + (g_rippleMaxWidth - g_rippleMinWidth) * fade; // name guessed: the width of the wave
        float scale2 = g_rippleMinStretch + (g_rippleMaxStretch - g_rippleMinStretch) * fade; // name guessed

        float a = (1.1f * phase);                  // name guessed
        MEVector3 position; // name guessed
        position.m_x = g_rippleOffsetY + scale * (0.5 * cos(a) + sin(phase));
        position.m_z = 0.0f;
        float c = phase * 1.3f;                  // name guessed
        float b = phase * 1.2f;                  // name guessed
        position.m_y = g_rippleOffsetX + (0.5 * sin(c) + sin(b)) * scale + index * g_rippleSpread;
        matrix.SetPosition(position);
        matrix.m_values[0] = 1.0f + (float) (cos(phase) - 0.5 * sin(a)) * scale2 * 0.2f;
        matrix.m_values[5] = 1.0f + (float) ((0.5 * cos(c)) + cos(b)) * scale2 * 0.3f;

        (*it)->m_matrix = matrix;
        (*it)->Update();
    }
}

// Draws the material as a strip 0.2 wide in the left edge, its height kept
// in proportion to the texture, then the children.
// FUNCTION: GRACHTEN 0x0044d4c0
void CRipplingTextControl::Draw()
{
    static const float width = 0.2f; // name guessed
    MEMaterial* material = (MEMaterial*) (MEReferencable*) m_logo;                // cast guessed
    METexture* texture = (METexture*) (MEReferencable*) material->m_texture;          // cast guessed
    float aspect = texture ? (float) (int) texture->m_width / (int) texture->m_height : 1.0f;
    RECT& viewport = g_3dAPI->m_viewport;
    float height = width / ((float) (viewport.bottom - viewport.top) / (viewport.right - viewport.left) * aspect);
    MEDrawRectangle(0.0f, 1.0f - height, width, height, &m_logo, &g_colorWhite);

    for (std::vector<MERefPtr<MEControl> >::iterator it = m_lines.begin(); it != m_lines.end(); it++) {
        (*it)->Draw();
    }
}

// METextControl's distance, which the exe folds this with.
float CRipplingTextControl::GetDrawDepth()
{
    return -10999.0f;
}
