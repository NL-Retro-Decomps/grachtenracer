#include "ripplingtextcontrol.h"

#include "engine/me3dapi.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "game.h"
#include "module.h" // g_unk0x520028

DECOMP_SIZE_ASSERT(CRipplingTextControl, 0xb8)

// FUNCTION: GRACHTEN 0x0044cea0
CRipplingTextControl::CRipplingTextControl() : m_unk0xa0(g_game->m_time - 7000)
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
void CRipplingTextControl::FUN_0044d010(const char* p_text)
{
    ClearLines(m_unk0xa4);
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
        m_unk0xa4.push_back(ref);
    } while (line = next);
    free(text);
    m_unk0xa0 = g_game->m_time;
}

// FUNCTION: GRACHTEN 0x0044d190
void CRipplingTextControl::FUN_0044d190(const char* p_image, const char* p_alpha)
{
    MEMaterial material; // name guessed
    material.m_unk0x20 = p_image;
    material.m_unk0x24 = p_alpha ? p_alpha : g_unk0x520028;
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    material.m_unk0x28 = p_alpha ? 7 : 1;
    m_unk0xb4 = MELoadTexture(material);
}

// FUNCTION: GRACHTEN 0x0044d2a0
bool CRipplingTextControl::IsDone() // name guessed
{
    return g_game->m_time - m_unk0xa0 >= 7000;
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
// 96.68%: the original adds the iterator before reloading the index at the
// end of the loop body; ours adds it in the for header, which moves the
// instruction one slot and the jump target with it.
// FUNCTION: GRACHTEN 0x0044d2c0
void CRipplingTextControl::VTable0x08()
{
    int now = g_game->m_time;                    // name guessed: milliseconds of game time
    int elapsed = ((now - (int) m_unk0xa0) % 7000); // name guessed: milliseconds into the seven seconds
    int index = 0;                               // name guessed
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_unk0xa4.begin(); it != m_unk0xa4.end(); it++, index++) {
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
        matrix.m_unk0x00[0] = 1.0f + (float) (cos(phase) - 0.5 * sin(a)) * scale2 * 0.2f;
        matrix.m_unk0x00[5] = 1.0f + (float) ((0.5 * cos(c)) + cos(b)) * scale2 * 0.3f;

        (*it)->m_matrix = matrix;
        (*it)->VTable0x08();
    }
}

// Draws the material as a strip 0.2 wide in the left edge, its height kept
// in proportion to the texture, then the children.
// FUNCTION: GRACHTEN 0x0044d4c0
void CRipplingTextControl::VTable0x0c()
{
    static const float width = 0.2f; // name guessed
    MEMaterial* material = (MEMaterial*) (MEReferencable*) m_unk0xb4;                // cast guessed
    METexture* texture = (METexture*) (MEReferencable*) material->m_unk0x50;          // cast guessed
    float aspect = texture ? (float) (int) texture->m_unk0x08 / (int) texture->m_unk0x0c : 1.0f;
    RECT& viewport = g_unk0x522e6c->m_viewport;
    float height = width / ((float) (viewport.bottom - viewport.top) / (viewport.right - viewport.left) * aspect);
    FUN_00498250(0.0f, 1.0f - height, width, height, &m_unk0xb4, &g_colorWhite);

    for (std::vector<MERefPtr<MEControl> >::iterator it = m_unk0xa4.begin(); it != m_unk0xa4.end(); it++) {
        (*it)->VTable0x0c();
    }
}
