#include <math.h>

#include "game.h"
#include "gameinfo.h"
#include "menu.h"
#include "objectlist.h"
#include "sound.h"

extern char g_unk0x520028[];

// FUNCTION: GRACHTEN 0x00415f60
CCharacterMenu::CCharacterMenu() : m_unk0x90(0)
{
    m_unk0x44 = 1.5707964f;
}

// FUNCTION: GRACHTEN 0x00415f90
CString CCharacterMenu::VTable0x18()
{
    return "CharMenu";
}

// FUNCTION: GRACHTEN 0x00415fc0
undefined4 CCharacterMenu::VTable0x1c()
{
    return 0x2729;
}

// FUNCTION: GRACHTEN 0x00415fd0
int CCharacterMenu::VTable0x24()
{
    return 15;
}

// CGameInfo's member at 0x10 has the layout of a vector of pointers.
// name guessed
static inline std::vector<CGameInfoStrings*>& GetEntries(CGameInfo* p_info)
{
    return *(std::vector<CGameInfoStrings*>*) &p_info->m_unk0x10;
}

// The entry of the game info that the selected item of the menu stands for,
// or NULL. The menus before this one call it on the character menu.
// names guessed
// FUNCTION: GRACHTEN 0x004160a0
CGameInfoStrings* CCharacterMenu::GetSelectedEntry()
{
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
    CGameInfo* info; // name guessed
    if (m_unk0x18 && (info = GetGameInfo()) != NULL && item) {
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CGameInfoStrings* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && item->m_index == (int) i) {
                return candidate;
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004160f0
int CCharacterMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    FUN_00416c00();
    CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
    CGameInfo* info; // name guessed
    if (item && item->m_active && m_unk0x18 && (info = GetGameInfo()) != NULL) {
        CGameInfoStrings* entry = NULL; // name guessed
        for (unsigned int i = 0; i < GetEntries(info).size(); i++) {
            CGameInfoStrings* candidate = GetEntries(info)[i]; // name guessed
            if (candidate && item->m_index == (int) i) {
                entry = candidate;
                break;
            }
        }
        if (entry) {
            SetState(6);
            m_unk0x2c->FUN_0044f330(true);
            return 14;
        }
    }
    return 0;
}

// FUNCTION: GRACHTEN 0x00416170
void CCharacterMenu::VTable0x2c()
{
    float time = g_game->m_time * 0.001f; // name guessed: in seconds
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    m_unk0x4c.Translate(MEVector3(0.0f, cos(time * 0.25) * 0.05, 0.0f));
    CMenuModule::VTable0x2c();
}

// Sets the vector at 0x10 and shows the current item again. name guessed
// FUNCTION: GRACHTEN 0x00416760
void CMenuModuleUnk0x18::SetUnk0x10(MEVector3 p_value)
{
    m_unk0x10 = p_value;
    VTable0x00(GetCurrentItem(), false);
}

// FUNCTION: GRACHTEN 0x00416790
void CCharacterMenu::VTable0x10()
{
    FUN_0041b4c0();
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;
    g_objectList.m_unk0x00 = m_unk0x90;
    if (g_objectList.m_unk0x04) {
        g_objectList.m_unk0x04->m_directionalLight = m_unk0x94;
    }
    CMenuModule::VTable0x10();
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00416c00
void CCharacterMenu::FUN_00416c00()
{
    // TODO
}
#pragma auto_inline(on)

// One of three texts from the string table, or an empty text. The menu's
// slot 0x00416c00 asks for it with a number it reads at 0x80 of an entry.
// FUNCTION: GRACHTEN 0x00417240
CString CCharacterMenu::GetText(int p_index) // name guessed
{
    switch (p_index) {
    case 0:
        return g_stringTable.GetString(10072);
    case 1:
        return g_stringTable.GetString(10073);
    case 2:
        return g_stringTable.GetString(10074);
    }
    return g_unk0x520028;
}
