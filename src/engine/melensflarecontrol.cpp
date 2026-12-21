#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/meutil.h"
#include "engine/mematerial.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(MELensFlareControl, 0xd4)

// FUNCTION: GRACHTEN 0x00484ef0
MELensFlareControl::MELensFlareControl(const MEVector3& p_direction) :
    m_direction(p_direction), m_unk0xcc(1.0f), m_unk0xd0(false)
{
    float scale = 1.0f / m_direction.Length();
    m_direction.m_x *= scale;
    m_direction.m_y *= scale;
    m_direction.m_z *= scale;
    FUN_00485580();
}

// FUNCTION: GRACHTEN 0x00485000
float MELensFlareControl::VTable0x1c()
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
void MELensFlareControl::FUN_00485580()
{
    MEMaterial material; // name guessed
    material.m_unk0x28 = 2;
    material.SetColor(g_colorWhite);
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x20 = "Flare1.bmp";
    material.m_unk0x40 = true;
    m_textures.push_back(MELoadTexture(material));
    material.m_unk0x20 = "Flare2.bmp";
    m_textures.push_back(MELoadTexture(material));
    material.m_unk0x20 = "Flare3.bmp";
    m_textures.push_back(MELoadTexture(material));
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
    m_unk0xcc = 0.1f;
}

// MEPick's layout with both vectors built through the out-of-line CThreeDwords
// constructor (0x00404520), as this function's inline budget leaves them. The
// MEPick& cast relies on both vector types being three floats, as the
// cameras' CCameraHit does (game/camerautil.h). names guessed
struct CFlarePick { // SIZE 0x24
    CFlarePick() : m_unk0x20(0) {}

    CString m_unk0x00;      // 0x00
    CString m_unk0x04;      // 0x04
    CThreeDwords m_unk0x08; // 0x08
    CThreeDwords m_unk0x14; // 0x14
    undefined4 m_unk0x20;   // 0x20
};

DECOMP_SIZE_ASSERT(CFlarePick, 0x24)

// FUNCTION: GRACHTEN 0x00485a60
void MELensFlareControl::VTable0x0c()
{
    if (g_unk0x522e6c->m_projection != 1) {
        return;
    }
    if (m_unk0xd0) {
        // Something between the camera and the light hides the flare.
        CFlarePick pick; // name guessed
        CThreeDwords offset(m_direction.m_x * 1000.0f, m_direction.m_y * 1000.0f, m_direction.m_z * 1000.0f); // name guessed
        MEVector3 camera = g_unk0x522e6c->m_unk0x300.GetTranslation(); // name guessed
        CThreeDwords to(offset.m_unk0x00 + camera.m_x, offset.m_unk0x04 + camera.m_y, offset.m_unk0x08 + camera.m_z); // name guessed
        MEVector3 from = g_unk0x522e6c->m_unk0x300.GetTranslation(); // name guessed
        if (g_world->VTable0x28(from, (const MEVector3&) to, (MEPick&) pick)) {
            return;
        }
    }

    CThreeDwords offset(m_direction.m_x * 1000.0f, m_direction.m_y * 1000.0f, m_direction.m_z * 1000.0f); // name guessed
    MEVector3 camera = g_unk0x522e6c->m_unk0x300.GetTranslation(); // name guessed
    CThreeDwords light(offset.m_unk0x00 + camera.m_x, offset.m_unk0x04 + camera.m_y, offset.m_unk0x08 + camera.m_z); // name guessed
    (MEVector3&) light = g_unk0x522e6c->m_unk0x2d0.TransformPoint((const MEVector3&) light);
    MEVector2 screen = g_unk0x522e6c->Project((const MEVector3&) light); // name guessed
    if (light.m_unk0x08 <= 0.0f || screen.m_x <= 0.0f) {
        return;
    }
    float width = g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left; // name guessed
    if (screen.m_x >= width || screen.m_y <= 0.0f) {
        return;
    }
    int height = g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top; // name guessed
    if (screen.m_y >= height) {
        return;
    }

    // Where the light is, from the centre of the screen. names guessed
    float centerX = screen.m_x / width - 0.5;
    float centerY = screen.m_y / height - 0.5;
    for (unsigned int i = 0; i < m_parts.size(); i++) {
        if (m_parts[i].m_unk0x0c < 0 || m_parts[i].m_unk0x0c >= m_textures.size()) {
            continue;
        }
        float scaleX = 1.0f; // name guessed
        float scaleY = 1.0f; // name guessed
        float aspect = (float) (g_unk0x522e6c->m_viewport.bottom - g_unk0x522e6c->m_viewport.top) /
                       (g_unk0x522e6c->m_viewport.right - g_unk0x522e6c->m_viewport.left); // name guessed
        if (aspect > 1.0f) {
            scaleY = aspect;
        }
        else {
            scaleX = aspect;
        }
        float x = centerX * m_parts[i].m_position + 0.5 - scaleX * m_parts[i].m_size * 0.5f; // name guessed
        float y = centerY * m_parts[i].m_position + 0.5 - scaleY * m_parts[i].m_size * 0.5f; // name guessed
        if (m_parts[i].m_unk0x0c >= m_textures.size()) {
            continue;
        }
        float intensity = m_unk0xcc; // name guessed
        MEColor color(
            m_parts[i].m_color.m_red * intensity, m_parts[i].m_color.m_green * intensity,
            m_parts[i].m_color.m_blue * intensity
        ); // name guessed
        FUN_00498250(
            x, y, scaleX * m_parts[i].m_size, scaleY * m_parts[i].m_size, &m_textures[m_parts[i].m_unk0x0c], &color
        );
    }
}

// The part list's insert (0x00486020, called from FUN_00485580) copies its
// elements through std::_Construct at 0x00486320; this unused call keeps the
// build emitting that copy. name guessed
#pragma inline_depth(0)
void FUN_parts_construct_holder(MELensFlarePart* p_dest, const MELensFlarePart& p_part) // name guessed
{
    std::_Construct(p_dest, p_part);
}
#pragma inline_depth()

// The lens flare reader (0x00485100) clears the texture list and
// MEModelControl::SetModel (0x0047f630) the model control's list through the
// two-iterator erase of vector<MERefPtr<MEReferencable>>, out of line at
// 0x00485f80; this unused call keeps the build emitting that copy until
// SetModel is decompiled. name guessed
#pragma inline_depth(0)
void FUN_textures_erase_holder(std::vector<MERefPtr<MEReferencable> >& p_textures) // name guessed
{
    p_textures.erase(p_textures.begin(), p_textures.end());
}
#pragma inline_depth()

