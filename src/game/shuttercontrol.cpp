/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "shuttercontrol.h"

#include "game.h"
#include "menu.h"
#include "module.h"
#include "sound.h"
#include "unknowns.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"

// The colours of the texts on the panel.

// GLOBAL: GRACHTEN 0x00521bf4
static MEColor g_textColor = MEColor(0x7d, 0xff, 0xad);

// GLOBAL: GRACHTEN 0x00521bf0
static MEColor g_titleColor = MEColor(0xb1, 0xff, 0xcd);

// GLOBAL: GRACHTEN 0x0050e378
static const char* g_fontFile = "Media\\Textures\\Font_Shadow.bmp"; // the font of the texts

// Where the texts go and how big they are.
// GLOBAL: GRACHTEN 0x004ed924
static const float g_titleCharWidth = 0.04f;

// GLOBAL: GRACHTEN 0x004ed928
static const float g_titleCharHeight = 0.06f;

// GLOBAL: GRACHTEN 0x004ed92c
static const float g_titleX = 0.37109375f;

// GLOBAL: GRACHTEN 0x004ed930
static const float g_titleY = 0.125f;

// GLOBAL: GRACHTEN 0x004ed934
static const float g_charSpacing = 0.003f;

// GLOBAL: GRACHTEN 0x004ed938
static const float g_nameX = 0.390625f;

// GLOBAL: GRACHTEN 0x004ed93c
static const float g_valueX = 0.5859375f;

// GLOBAL: GRACHTEN 0x004ed940
static const float g_charWidth = 0.025f;

// GLOBAL: GRACHTEN 0x004ed944
static const float g_charHeight = 0.05f;

// GLOBAL: GRACHTEN 0x004ed948
static const float g_captionX = 0.37109375f;

// GLOBAL: GRACHTEN 0x004ed94c
static const float g_captionY = 0.578125f;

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
    m_mode(3), m_slideTime(0.7f), m_showsBoat(false), m_progress(0.0f), m_upSound(NULL), m_downSound(NULL)
{
    MEMaterial panel; // name guessed
    panel.m_textureEffect = 1;
    panel.m_textureFilename = "Media\\Texture\\Main_Logo_Panel.bmp";
    panel.m_depthTest = false;
    panel.m_depthWrite = false;
    panel.m_skipLevels = 0;
    panel.m_disableFog = true;
    AssignRefWithHolder(m_panel, MELoadMaterial(panel));

    MEMaterial boat; // name guessed
    boat.m_textureEffect = 7;
    boat.m_textureFilename = "Media\\Texture\\loadboat.bmp";
    boat.m_alphaFilename = "Media\\Texture\\loadboat_alpha.bmp";
    boat.m_depthTest = false;
    boat.m_depthWrite = false;
    boat.m_skipLevels = 0;
    boat.m_disableFog = true;
    m_boat = MELoadMaterial(boat);

    m_upSound = g_audioManager->GetStereoSource("Media\\Menu\\PanelUp.wav", (MEObject*) this, true);
    m_downSound = g_audioManager->GetStereoSource("Media\\Menu\\PanelDown.wav", (MEObject*) this, true);

    m_texts.push_back(new METextControl(
        g_titleX, g_titleY, g_titleCharWidth, g_titleCharHeight, g_charSpacing, g_stringTable.GetString(10012),
        g_titleColor, g_fontFile, true, true, 0
    ));
    m_texts.back()->SetVisible(false);

    // Each text is a name and, after a '#', its value. names guessed
    for (int i = 0; i < 8; i++) {
        CString name = g_stringTable.GetString(i + 10013);
        CString value;
        int hash = name.Find('#');
        if (hash != -1) {
            value = name.Right(name.GetLength() - hash - 1);
            name = name.Left(hash);
        }
        float step = g_charHeight * 0.8f;
        m_texts.push_back(new METextControl(
            g_nameX, i * step + g_titleY + g_titleCharHeight, g_charWidth, g_charHeight, g_charSpacing, name,
            g_textColor, g_fontFile, true, true, 0
        ));
        m_texts.back()->SetVisible(false);
        m_texts.push_back(new METextControl(
            g_valueX, i * step + g_titleY + g_titleCharHeight, g_charWidth, g_charHeight, g_charSpacing,
            value, g_textColor, g_fontFile, true, true, 0
        ));
        m_texts.back()->SetVisible(false);
    }

    m_caption = new METextControl(
        g_captionX, g_captionY, g_charWidth, g_charHeight, g_charSpacing, "", g_textColor,
        g_fontFile, true, true, 0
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
    if (m_upSound) {
        m_upSound->Release(false);
        m_upSound = NULL;
    }
    if (m_downSound) {
        m_downSound->Release(false);
        m_downSound = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0044f290
void CShutterControl::Raise()
{
    m_mode = 0;
    if (m_upSound != NULL) {
        m_upSound->Play(false);
    }
}

// FUNCTION: GRACHTEN 0x0044f2b0
void CShutterControl::Lower()
{
    m_mode = 2;
    if (m_downSound != NULL) {
        m_downSound->Play(false);
    }
}

// The original reads the pointer through the one-instruction getter the linker
// keeps once (0x0042bc20, see CMenuControlHolder::Get); the cast to that holder
// type is ours.
// FUNCTION: GRACHTEN 0x0044f2d0
void CShutterControl::SetText(const CString& p_text)
{
    if (m_caption) {
        ((METextControl*) ((CMenuControlHolder&) m_caption).Get())->SetText(p_text);
    }
}

// FUNCTION: GRACHTEN 0x0044f330
void CShutterControl::ShowTexts(bool p_show)
{
    for (unsigned int i = 0; i < m_texts.size(); i++) {
        m_texts[i]->m_visible = p_show;
    }
}

// Shows the secret level text on the panel's second text control and empties
// the others; the second one is also switched to p_show. Does nothing when
// p_show is false. names guessed
// FUNCTION: GRACHTEN 0x0044f360
void CShutterControl::ShowSecretLevel(bool p_show)
{
    if (p_show) {
        for (unsigned int i = 0; i < m_texts.size(); i++) {
            switch (i) {
            case 1:
                ((METextControl*) ((CMenuControlHolder&) m_texts[1]).Get())->SetText("You've found the secret level...");
                m_texts[1]->m_visible = p_show;
                break;
            default:
                ((METextControl*) ((CMenuControlHolder&) m_texts[i]).Get())->SetText("");
                break;
            }
        }
    }
}

// Where the second sprite goes and how big it is.
// GLOBAL: GRACHTEN 0x004ed910
static const float g_boatStartX = 0.1171875f;

// GLOBAL: GRACHTEN 0x004ed914
static const float g_boatEndX = 0.76171875f;

// GLOBAL: GRACHTEN 0x004ed91c
static const float g_boatWidth = 0.125f;

// GLOBAL: GRACHTEN 0x004ed920
static const float g_boatHeight = 0.078125f;

// As in SetCellMatrix, pass the control last so VC6 keeps it in EDI
// while constructing the transform.
static inline void SetTextMatrix(const METransform& p_matrix, MEControl* p_control) // name guessed
{
    p_control->m_matrix = p_matrix;
}

// FUNCTION: GRACHTEN 0x0044f430
void CShutterControl::Draw()
{
    if (m_mode == 1) {
        return;
    }
    if (m_panel) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        MEDrawRectangle(0.0f, position.m_y, 1.0f, 1.0f, &m_panel, &g_colorWhite);
    }
    if (m_showsBoat && m_boat) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        MEDrawRectangle(
            (g_boatEndX - g_boatStartX) * m_progress + g_boatStartX, position.m_y + 0.72265625f,
            g_boatWidth, g_boatHeight, &m_boat, &g_colorWhite
        );
    }
    for (unsigned int i = 0; i < m_texts.size(); i++) {
        MEVector3 position = m_matrix.GetTranslation(); // name guessed
        MEVector3 offset(0.0f, position.m_y, 0.0f); // name guessed
        SetTextMatrix(METransform(offset), m_texts[i]);
        if (m_texts[i]->m_visible) {
            m_texts[i]->Draw();
        }
    }
    SetTextMatrix(METransform(MEVector3(0.0f, m_matrix.GetPosition().m_y, 0.0f)), m_caption);
    if (m_caption->m_visible) {
        m_caption->Draw();
    }
}

// FUNCTION: GRACHTEN 0x0044f5c0
float CShutterControl::GetDrawDepth()
{
    return -11000.0f;
}

// FUNCTION: GRACHTEN 0x0044f5d0
void CShutterControl::Update()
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
        height -= frameTime / (m_slideTime * 1000.0f);
        if (height < -1.1f) {
            height = -1.1f;
            m_mode = 1;
        }
        break;
    case 2:
        height += frameTime / (m_slideTime * 1000.0f);
        if (height > 0.0f) {
            height = 0.0f;
            m_mode = 3;
        }
        break;
    }
    position.m_y = height;
    m_matrix.SetPosition(position);
}
