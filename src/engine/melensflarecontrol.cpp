/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/meutil.h"
#include "engine/mematerial.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(MELensFlareControl, 0xd4)

// FUNCTION: GRACHTEN 0x00484ef0
MELensFlareControl::MELensFlareControl(const MEVector3& p_direction) :
    m_direction(p_direction), m_brightness(1.0f), m_canBeHidden(false)
{
    float scale = 1.0f / m_direction.Length();
    m_direction.m_x *= scale;
    m_direction.m_y *= scale;
    m_direction.m_z *= scale;
    SetDefaults();
}

// FUNCTION: GRACHTEN 0x00485000
float MELensFlareControl::GetDrawDepth()
{
    return -10997.0f;
}

DECOMP_SIZE_ASSERT(MELensFlarePart, 0x10)

// VC6's inline budget runs out inside the last part: the exe calls
// MEColor::MEColor (0x0042c840) and MELensFlarePart::MELensFlarePart
// (0x00485a30) there. The three constant-folded statements spend the remaining
// budget without emitting code, and the helper returns the last part's texture
// index. name guessed
static inline long LastFlareTextureIndex() // name guessed
{
    long value = 0;
    value = value + 0;
    value = value + 0;
    value = value + 0;
    return value;
}

// The default flare: three textures and thirteen parts, blue, grey and white,
// along the line through the centre of the screen. names guessed
// The texture list's insert (0x00412ce0) carries the name of the
// MERefPtr<MEControl> copy the linker folded it with.
// FUNCTION: GRACHTEN 0x00485580
void MELensFlareControl::SetDefaults()
{
    MEMaterial material; // name guessed
    material.m_textureEffect = 2;
    material.SetColor(g_colorWhite);
    material.m_depthTest = false;
    material.m_depthWrite = false;
    material.m_textureFilename = "Flare1.bmp";
    material.m_disableFog = true;
    m_textures.push_back(MELoadMaterial(material));
    material.m_textureFilename = "Flare2.bmp";
    m_textures.push_back(MELoadMaterial(material));
    material.m_textureFilename = "Flare3.bmp";
    m_textures.push_back(MELoadMaterial(material));
    m_parts.push_back(MELensFlarePart(1.2f, 0.2f, MEColor(0, 0, 0xfa), 1));
    m_parts.push_back(MELensFlarePart(0.82f, 0.15f, MEColor(0xc8, 0xc8, 0xc8), 1));
    m_parts.push_back(MELensFlarePart(0.65f, 0.1f, MEColor(0, 0, 0xfa), 2));
    m_parts.push_back(MELensFlarePart(0.6f, 0.15f, MEColor(0, 0, 0xfa), 1));
    m_parts.push_back(MELensFlarePart(0.5f, 0.1f, MEColor(0xc8, 0xc8, 0xc8), 2));
    m_parts.push_back(MELensFlarePart(0.2f, 0.03f, MEColor(0xfa, 0xfa, 0xfa), 2));
    m_parts.push_back(MELensFlarePart(-0.2f, 0.03f, MEColor(0xfa, 0xfa, 0xfa), 2));
    m_parts.push_back(MELensFlarePart(-0.4f, 0.2f, MEColor(0xc8, 0xc8, 0xc8), 2));
    m_parts.push_back(MELensFlarePart(-0.45f, 0.15f, MEColor(0xc8, 0xc8, 0xc8), 2));
    m_parts.push_back(MELensFlarePart(-0.5f, 0.1f, MEColor(0xc8, 0xc8, 0xc8), 1));
    m_parts.push_back(MELensFlarePart(-0.65f, 0.1f, MEColor(0, 0, 0xfa), 2));
    m_parts.push_back(MELensFlarePart(-0.75f, 0.3f, MEColor(0xc8, 0xc8, 0xc8), 2));
    m_parts.push_back(MELensFlarePart(-0.95f, 0.5f, MEColor(0xc8, 0xc8, 0xc8), LastFlareTextureIndex()));
    m_brightness = 0.1f;
}

// MEPick's layout with both vectors built through the out-of-line CThreeDwords
// constructor (0x00404520), as this function's inline budget leaves them. The
// MEPick& cast relies on both vector types being three floats, as the
// cameras' CCameraHit does (game/camerautil.h). names guessed
struct CFlarePick { // SIZE 0x24
    CFlarePick() : m_control(0) {}

    CString m_modelName;      // 0x00
    CString m_partName;      // 0x04
    CThreeDwords m_position; // 0x08
    CThreeDwords m_localPosition; // 0x14
    undefined4 m_control;   // 0x20
};

DECOMP_SIZE_ASSERT(CFlarePick, 0x24)

// The flare builds each vector through the out-of-line constructor. names guessed
#pragma inline_depth(0)
static inline MEVector3 FlareLocation(const MEVector3& p_direction)
{
    MEVector3 offset(p_direction.m_x * 1000.0f, p_direction.m_y * 1000.0f, p_direction.m_z * 1000.0f); // name guessed
    MEVector3 camera = g_3dAPI->m_cameraTransform.GetTranslation(); // name guessed
    return MEVector3(camera.m_x + offset.m_x, camera.m_y + offset.m_y, camera.m_z + offset.m_z);
}
#pragma inline_depth()

// As in MEDirectionalLight, convert each channel separately. names guessed
static inline MEColor ScaleColor(const MEColor& p_color, float p_scale)
{
    int blue = p_color.m_blue * p_scale;
    int green = p_color.m_green * p_scale;
    int red = p_color.m_red * p_scale;
    return MEColor(red, green, blue);
}

static inline int GetProjection(const ME3DAPI* p_api) // name guessed
{
    return p_api->m_projection;
}

// FUNCTION: GRACHTEN 0x00485a60
void MELensFlareControl::Draw()
{
    if (GetProjection(g_3dAPI) != 1) {
        return;
    }
    if (m_canBeHidden) {
        // Something between the camera and the light hides the flare.
        CFlarePick pick; // name guessed
        MEVector3 to = FlareLocation(m_direction); // name guessed
        MEVector3 from = g_3dAPI->m_cameraTransform.GetTranslation(); // name guessed
        if (g_world->Pick(from, to, (MEPick&) pick)) {
            return;
        }
    }

    MEVector3 light = FlareLocation(m_direction); // name guessed
    light = g_3dAPI->m_viewTransform.TransformPoint(light);
    MEVector2 screen = g_3dAPI->Project(light); // name guessed
    if (light.m_z <= 0.0f || screen.m_x <= 0.0f) {
        return;
    }
    float width = g_3dAPI->m_viewport.right - g_3dAPI->m_viewport.left; // name guessed
    if (screen.m_x >= width || screen.m_y <= 0.0f) {
        return;
    }
    int height = g_3dAPI->m_viewport.bottom - g_3dAPI->m_viewport.top; // name guessed
    if (screen.m_y >= height) {
        return;
    }

    // Where the light is, from the centre of the screen. names guessed
    float centerX = screen.m_x / width - 0.5;
    float centerY = screen.m_y / height - 0.5;
    for (unsigned int i = 0; i < m_parts.size(); i++) {
        if (m_parts[i].m_textureIndex < 0 || m_parts[i].m_textureIndex >= m_textures.size()) {
            continue;
        }
        float scaleX = 1.0f; // name guessed
        float scaleY = 1.0f; // name guessed
        float aspect = (float) (g_3dAPI->m_viewport.bottom - g_3dAPI->m_viewport.top) /
                       (g_3dAPI->m_viewport.right - g_3dAPI->m_viewport.left); // name guessed
        if (aspect > 1.0f) {
            scaleY = aspect;
        }
        else {
            scaleX = aspect;
        }
        float x = centerX * m_parts[i].m_position + 0.5 - scaleX * m_parts[i].m_size * 0.5f; // name guessed
        float y = centerY * m_parts[i].m_position + 0.5 - scaleY * m_parts[i].m_size * 0.5f; // name guessed
        if (m_parts[i].m_textureIndex >= m_textures.size()) {
            continue;
        }
        MEColor color = ScaleColor(m_parts[i].m_color, m_brightness); // name guessed
        MEDrawRectangle(
            x, y, scaleX * m_parts[i].m_size, scaleY * m_parts[i].m_size, &m_textures[m_parts[i].m_textureIndex], &color
        );
    }
}

