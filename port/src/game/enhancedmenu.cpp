/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "enhancedmenu.h"

#include "engine/me3dapi.h"
#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "game.h"
#include "hudstyle.h"
#include "settings.h"
#include "sound.h"
#include "textboxcontrol.h"

static const MESize2 g_textSize(0.03125f, 0.041666668f); // of the box for a new player
static const float g_border = 0.009375f;
static const MEColor g_titleColor(0xb1, 0xcd, 0xff);
static const MEColor g_rowColor(0xff, 0xff, 0xff);
static const MEColor g_unusedColor(0x70, 0x78, 0x88); // what the original game doesn't look at

static const char* g_viewNames[PORT_VIEW_COUNT] = {"Origineel", "400 meter", "800 meter", "Hele baan"};
static const char* g_fogNames[PORT_FOG_COUNT] = {"Origineel", "Licht", "Uit"};
static const char* g_edgesNames[PORT_EDGES_COUNT] = {"Origineel", "Glad", "Extra glad"};
static const char* g_texturesNames[PORT_TEXTURES_COUNT] = {"Origineel", "Scherp"};
static const char* g_waterNames[PORT_WATER_COUNT] = {"Origineel", "Fijn"};

CEnhancedMenu::CEnhancedMenu()
    : m_row(ROW_MODE), m_heldKey(0), m_repeatDelay(0.0f), m_shutterRaised(false), m_done(false)
{
}

void CEnhancedMenu::Open()
{
    new MEWorld; // becomes g_world
    g_world->AddChild(new MEBackground(g_colorWhite, "Background.bmp"));

    m_box = new CTextBoxControl("textbox.bmp", "textbox_alpha.bmp", "Media\\textures\\Font_Shadow.bmp", g_textSize,
                                g_textSize);
    m_box->m_titleTopColor = g_titleColor;
    m_box->m_titleBottomColor = g_titleColor;
    m_box->m_lineSpace = 0.004166667f;
    const RECT& viewport = g_3dAPI->m_viewport;
    m_box->m_border.m_x = g_border;
    m_box->m_border.m_y = g_border * (viewport.right - viewport.left) / (viewport.bottom - viewport.top);
    m_box->SetTitle(std::string(g_stringTable.GetString(10145)), false);
    m_box->AddColumn(0.015f, 0, false); // room at the edge, as in the help
    m_box->AddColumn(0.27f, 0, false);
    m_box->AddColumn(0.29f, 0, false);
    for (int i = 0; i < ROW_COUNT; i++) {
        m_box->AddRow(g_rowColor, g_rowColor, true);
    }
    m_box->SetCell(1, ROW_MODE, std::string("Spel"));
    m_box->SetCell(1, ROW_VIEW, std::string("Zicht"));
    m_box->SetCell(1, ROW_FOG, std::string("Mist"));
    m_box->SetCell(1, ROW_EDGES, std::string("Randen"));
    m_box->SetCell(1, ROW_TEXTURES, std::string("Texturen"));
    m_box->SetCell(1, ROW_WATER, std::string("Water"));
    m_box->SetCell(1, ROW_HINT, std::string("F5 wisselt tijdens de race"));
    m_box->SetRowColors(ROW_HINT, g_titleColor, g_titleColor);
    m_box->SetCell(1, ROW_BACK, std::string("Terug"));
    ShowSettings();
    m_box->SetHighlight(m_row);
    MEVector2 size = m_box->GetSize();
    m_box->SetPosition(MEVector2((1.0f - size.m_x) * 0.5f, (1.0f - size.m_y) * 0.5f));
    g_world->AddChild(m_box);

    m_shutter = new CShutterControl();
    g_world->AddChild(m_shutter);
}

void CEnhancedMenu::Close()
{
    m_box = NULL;
    m_shutter = NULL;
    MERelease(g_world);
}

int CEnhancedMenu::Update()
{
    CModule::Update();
    g_game->Update();
    MEReadInput();
    if (!m_done) {
        HandleKeys();
    }
    g_world->Update();
    g_3dAPI->BeginScene();
    g_world->Draw();
    g_3dAPI->EndScene();
    g_3dAPI->Flip();
    if (!m_shutterRaised) {
        m_shutter->Raise();
        m_shutterRaised = true;
    }
    // The shutter: 2 is on its way down, 3 is down.
    if (m_done) {
        if (m_shutter->m_mode == 3) {
            return CHOICE_ADVANCED;
        }
        if (m_shutter->m_mode != 2) {
            m_shutter->Lower();
        }
    }
    return 0;
}

bool CEnhancedMenu::Hits(int p_key)
{
    if (!g_keyboard->IsKeyDown(p_key)) {
        if (m_heldKey == p_key) {
            m_heldKey = 0;
        }
        return false;
    }
    if (m_heldKey != p_key) {
        m_heldKey = p_key;
        m_repeatDelay = 0.4f;
        return true;
    }
    m_repeatDelay -= g_game->m_frameTime * 0.001f;
    if (m_repeatDelay > 0.0f) {
        return false;
    }
    m_repeatDelay = 0.2f;
    return true;
}

void CEnhancedMenu::HandleKeys()
{
    if (Hits(VK_UP)) {
        Move(-1);
    }
    else if (Hits(VK_DOWN)) {
        Move(1);
    }
    else if (Hits(VK_LEFT)) {
        Change(-1);
    }
    else if (Hits(VK_RIGHT)) {
        Change(1);
    }
    else if (Hits(VK_RETURN) || Hits(VK_SPACE)) {
        if (m_row == ROW_BACK) {
            m_done = true;
        }
        else {
            Change(1);
        }
    }
    else if (Hits(VK_ESCAPE)) {
        m_done = true;
    }
}

// Past the lines that do nothing now.
void CEnhancedMenu::Move(int p_step)
{
    do {
        m_row = (m_row + p_step + ROW_COUNT) % ROW_COUNT;
    } while (m_row == ROW_HINT || (!g_portSettings.m_enhanced && m_row > ROW_MODE && m_row < ROW_HINT));
    m_box->SetHighlight(m_row);
}

void CEnhancedMenu::Change(int p_step)
{
    switch (m_row) {
    case ROW_MODE:
        g_portSettings.m_enhanced = !g_portSettings.m_enhanced;
        break;
    case ROW_VIEW:
        g_portSettings.m_view = (g_portSettings.m_view + p_step + PORT_VIEW_COUNT) % PORT_VIEW_COUNT;
        break;
    case ROW_FOG:
        g_portSettings.m_fog = (g_portSettings.m_fog + p_step + PORT_FOG_COUNT) % PORT_FOG_COUNT;
        break;
    case ROW_EDGES:
        g_portSettings.m_edges = (g_portSettings.m_edges + p_step + PORT_EDGES_COUNT) % PORT_EDGES_COUNT;
        break;
    case ROW_TEXTURES:
        g_portSettings.m_textures = (g_portSettings.m_textures + p_step + PORT_TEXTURES_COUNT) % PORT_TEXTURES_COUNT;
        break;
    case ROW_WATER:
        g_portSettings.m_water = (g_portSettings.m_water + p_step + PORT_WATER_COUNT) % PORT_WATER_COUNT;
        break;
    default:
        return;
    }
    PortSaveSettings();
    ShowSettings();
}

void CEnhancedMenu::ShowSettings()
{
    bool enhanced = g_portSettings.m_enhanced;
    m_box->SetCell(2, ROW_MODE, std::string(enhanced ? "Verbeterd" : "Origineel"));
    m_box->SetCell(2, ROW_VIEW, std::string(g_viewNames[enhanced ? g_portSettings.m_view : PORT_VIEW_ORIGINAL]));
    m_box->SetCell(2, ROW_FOG, std::string(g_fogNames[enhanced ? g_portSettings.m_fog : PORT_FOG_ORIGINAL]));
    m_box->SetCell(2, ROW_EDGES, std::string(g_edgesNames[PortGetEdges()]));
    m_box->SetCell(2, ROW_TEXTURES, std::string(g_texturesNames[PortGetTextures()]));
    m_box->SetCell(2, ROW_WATER, std::string(g_waterNames[PortGetWater()]));
    const MEColor& color = enhanced ? g_rowColor : g_unusedColor;
    for (int row = ROW_MODE + 1; row < ROW_HINT; row++) {
        m_box->SetRowColors(row, color, color);
    }
}
