#include "shuttercontrol.h"

#include "game.h"
#include "menu.h"
#include "module.h"
#include "sound.h"
#include "unknowns.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00521bf4
static MEColor g_unk0x521bf4 = MEColor(0x7d, 0xff, 0xad);

// GLOBAL: GRACHTEN 0x00521bf0
static MEColor g_unk0x521bf0 = MEColor(0xb1, 0xff, 0xcd);

// GLOBAL: GRACHTEN 0x0050e378
static const char* g_unk0x50e378 = "Media\\Textures\\Font_Shadow.bmp"; // the font of the texts

// Where the texts go and how big they are.
// GLOBAL: GRACHTEN 0x004ed924
static const float g_unk0x4ed924 = 0.04f;

// GLOBAL: GRACHTEN 0x004ed928
static const float g_unk0x4ed928 = 0.06f;

// GLOBAL: GRACHTEN 0x004ed92c
static const float g_unk0x4ed92c = 0.37109375f;

// GLOBAL: GRACHTEN 0x004ed930
static const float g_unk0x4ed930 = 0.125f;

// GLOBAL: GRACHTEN 0x004ed934
static const float g_unk0x4ed934 = 0.003f;

// GLOBAL: GRACHTEN 0x004ed938
static const float g_unk0x4ed938 = 0.390625f;

// GLOBAL: GRACHTEN 0x004ed93c
static const float g_unk0x4ed93c = 0.5859375f;

// GLOBAL: GRACHTEN 0x004ed940
static const float g_unk0x4ed940 = 0.025f;

// GLOBAL: GRACHTEN 0x004ed944
static const float g_unk0x4ed944 = 0.05f;

// GLOBAL: GRACHTEN 0x004ed948
static const float g_unk0x4ed948 = 0.37109375f;

// GLOBAL: GRACHTEN 0x004ed94c
static const float g_unk0x4ed94c = 0.578125f;

static inline void AssignRefWithHolder(MERefPtr<MEReferencable>& p_dst, const MERefPtr<MEReferencable>& p_src) // name guessed
{
    if (p_dst.m_ptr != p_src.m_ptr) {
        if (p_dst.m_ptr) {
            p_dst.m_ptr->ReleaseCount();
            p_dst.m_ptr = NULL;
        }
        p_dst.m_ptr = p_src.m_ptr;
        ((CRefHolder*) &p_dst)->AddRefHolder();
    }
}

// FUNCTION: GRACHTEN 0x0044ea60
CShutterControl::CShutterControl() :
    m_mode(3), m_unk0xa4(0.7f), m_unk0xa8(false), m_unk0xac(0.0f), m_unk0xcc(NULL), m_unk0xd0(NULL)
{
    MEMaterial panel; // name guessed
    panel.m_unk0x28 = 1;
    panel.m_unk0x20 = "Media\\Texture\\Main_Logo_Panel.bmp";
    panel.m_unk0x39 = false;
    panel.m_unk0x3a = false;
    panel.m_unk0x34 = 0;
    panel.m_unk0x40 = true;
    AssignRefWithHolder(m_unk0xc4, MELoadTexture(panel));

    MEMaterial boat; // name guessed
    boat.m_unk0x28 = 7;
    boat.m_unk0x20 = "Media\\Texture\\loadboat.bmp";
    boat.m_unk0x24 = "Media\\Texture\\loadboat_alpha.bmp";
    boat.m_unk0x39 = false;
    boat.m_unk0x3a = false;
    boat.m_unk0x34 = 0;
    boat.m_unk0x40 = true;
    m_unk0xc8 = MELoadTexture(boat);

    m_unk0xcc = g_audioManager->GetStereoSource("Media\\Menu\\PanelUp.wav", (MEObject*) this, true);
    m_unk0xd0 = g_audioManager->GetStereoSource("Media\\Menu\\PanelDown.wav", (MEObject*) this, true);

    m_unk0xb4.push_back(new METextControl(
        g_unk0x4ed92c, g_unk0x4ed930, g_unk0x4ed924, g_unk0x4ed928, g_unk0x4ed934, g_stringTable.GetString(10012),
        g_unk0x521bf0, g_unk0x50e378, true, true, 0
    ));
    m_unk0xb4.back()->m_unk0x19 = false;

    // Each text is a name and, after a '#', its value. names guessed
    for (int i = 0; i < 8; i++) {
        CString name = g_stringTable.GetString(i + 10013);
        CString value;
        int hash = name.Find('#');
        if (hash != -1) {
            value = name.Right(name.GetLength() - hash - 1);
            name = name.Left(hash);
        }
        float step = g_unk0x4ed944 * 0.8f;
        m_unk0xb4.push_back(new METextControl(
            g_unk0x4ed938, i * step + g_unk0x4ed930 + g_unk0x4ed928, g_unk0x4ed940, g_unk0x4ed944, g_unk0x4ed934, name,
            g_unk0x521bf4, g_unk0x50e378, true, true, 0
        ));
        m_unk0xb4.back()->m_unk0x19 = false;
        m_unk0xb4.push_back(new METextControl(
            g_unk0x4ed93c, i * step + g_unk0x4ed930 + g_unk0x4ed928, g_unk0x4ed940, g_unk0x4ed944, g_unk0x4ed934,
            value, g_unk0x521bf4, g_unk0x50e378, true, true, 0
        ));
        m_unk0xb4.back()->m_unk0x19 = false;
    }

    m_unk0xc0 = new METextControl(
        g_unk0x4ed948, g_unk0x4ed94c, g_unk0x4ed940, g_unk0x4ed944, g_unk0x4ed934, g_unk0x520028, g_unk0x521bf4,
        g_unk0x50e378, true, true, 0
    );
}

// FUNCTION: GRACHTEN 0x0044f0f0
CString CShutterControl::GetName()
{
    return "Shutter";
}

// FUNCTION: GRACHTEN 0x0044f140
CShutterControl::~CShutterControl()
{
    if (m_unk0xcc) {
        m_unk0xcc->Release(false);
        m_unk0xcc = NULL;
    }
    if (m_unk0xd0) {
        m_unk0xd0->Release(false);
        m_unk0xd0 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0044f290
void CShutterControl::FUN_0044f290() // name guessed
{
    m_mode = 0;
    if (m_unk0xcc != NULL) {
        m_unk0xcc->VTable0x1c(false);
    }
}

// FUNCTION: GRACHTEN 0x0044f2b0
void CShutterControl::FUN_0044f2b0() // name guessed
{
    m_mode = 2;
    if (m_unk0xd0 != NULL) {
        m_unk0xd0->VTable0x1c(false);
    }
}

// The original reads the pointer through the one-instruction getter the linker
// keeps once (0x0042bc20, see CMenuControlHolder::Get); the cast to that holder
// type is ours.
// FUNCTION: GRACHTEN 0x0044f2d0
void CShutterControl::SetText(const CString& p_text)
{
    if (m_unk0xc0) {
        ((METextControl*) ((CMenuControlHolder&) m_unk0xc0).Get())->SetText(p_text);
    }
}

// FUNCTION: GRACHTEN 0x0044f330
void CShutterControl::FUN_0044f330(bool p_unk) // name guessed
{
    for (unsigned int i = 0; i < m_unk0xb4.size(); i++) {
        m_unk0xb4[i]->m_unk0x19 = p_unk;
    }
}

extern char g_unk0x520028[]; // the empty string, in game/module.cpp

// Shows the secret level text on the panel's second text control and empties
// the others; the second one is also switched to p_unk. Does nothing when
// p_unk is false. names guessed
// FUNCTION: GRACHTEN 0x0044f360
void CShutterControl::FUN_0044f360(bool p_unk) // name guessed
{
    if (p_unk) {
        for (unsigned int i = 0; i < m_unk0xb4.size(); i++) {
            switch (i) {
            case 1:
                ((METextControl*) ((CMenuControlHolder&) m_unk0xb4[1]).Get())->SetText("You've found the secret level...");
                m_unk0xb4[1]->m_unk0x19 = p_unk;
                break;
            default:
                ((METextControl*) ((CMenuControlHolder&) m_unk0xb4[i]).Get())->SetText(g_unk0x520028);
                break;
            }
        }
    }
}

// Where the second sprite goes and how big it is.
// GLOBAL: GRACHTEN 0x004ed910
static const float g_unk0x4ed910 = 0.1171875f;

// GLOBAL: GRACHTEN 0x004ed914
static const float g_unk0x4ed914 = 0.76171875f;

// GLOBAL: GRACHTEN 0x004ed91c
static const float g_unk0x4ed91c = 0.125f;

// GLOBAL: GRACHTEN 0x004ed920
static const float g_unk0x4ed920 = 0.078125f;

// As in SetCellMatrix, pass the control last so VC6 keeps it in EDI
// while constructing the transform.
static inline void SetTextMatrix(const METransform& p_matrix, MEControl* p_control) // name guessed
{
    p_control->m_matrix = p_matrix;
}

// FUNCTION: GRACHTEN 0x0044f430
void CShutterControl::VTable0x0c()
{
    if (m_mode == 1) {
        return;
    }
    if (m_unk0xc4) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        FUN_00498250(0.0f, position.m_y, 1.0f, 1.0f, &m_unk0xc4, &g_colorWhite);
    }
    if (m_unk0xa8 && m_unk0xc8) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        FUN_00498250(
            (g_unk0x4ed914 - g_unk0x4ed910) * m_unk0xac + g_unk0x4ed910, position.m_y + 0.72265625f,
            g_unk0x4ed91c, g_unk0x4ed920, &m_unk0xc8, &g_colorWhite
        );
    }
    for (unsigned int i = 0; i < m_unk0xb4.size(); i++) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        MEVector3 offset(0.0f, position.m_y, 0.0f); // name guessed
        SetTextMatrix(METransform(offset), m_unk0xb4[i]);
        if (m_unk0xb4[i]->m_unk0x19) {
            m_unk0xb4[i]->VTable0x0c();
        }
    }
    SetTextMatrix(METransform(MEVector3(0.0f, m_matrix.GetPosition().m_y, 0.0f)), m_unk0xc0);
    if (m_unk0xc0->m_unk0x19) {
        m_unk0xc0->VTable0x0c();
    }
}

// FUNCTION: GRACHTEN 0x0044f5c0
float CShutterControl::VTable0x1c()
{
    return -11000.0f;
}

// FUNCTION: GRACHTEN 0x0044f5d0
void CShutterControl::VTable0x08()
{
    int frameTime = g_game->m_frameTime; // name guessed
    MEVector3 position = m_matrix.GetPosition(); // name guessed
    float height = position.m_y; // name guessed
    switch (m_mode) {
    case 1:
        height = -1.1f;
        break;
    case 3:
        height = 0.0f;
        break;
    case 0:
        height -= frameTime / (m_unk0xa4 * 1000.0f);
        if (height < -1.1f) {
            height = -1.1f;
            m_mode = 1;
        }
        break;
    case 2:
        height += frameTime / (m_unk0xa4 * 1000.0f);
        if (height > 0.0f) {
            height = 0.0f;
            m_mode = 3;
        }
        break;
    }
    position.m_y = height;
    m_matrix.SetPosition(position);
}
