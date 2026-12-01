#include "leveleditor.h"

#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "game.h"

// STUB: GRACHTEN 0x00423df0
CLevelEditor::CLevelEditor()
{
    // TODO
}

// STUB: GRACHTEN 0x00424060
CLevelEditor::~CLevelEditor()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0042b860
void CLevelEditor::Suspend() // name guessed
{
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
}

// FUNCTION: GRACHTEN 0x0042b890
void CLevelEditor::Resume() // name guessed
{
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
}
