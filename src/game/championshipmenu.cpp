#include "menu.h"

#include "gameinfo.h"
#include "sound.h"
#include "screens.h"

extern undefined4 g_skipTextureLevels;

struct MEColorCallbackData;
void FUN_0041a040(MEColorCallbackData* p_data); // game/menumodule.cpp

// The item value the championship menu gives every championship. name guessed
// GLOBAL: GRACHTEN 0x004eca58
static const float g_unk0x4eca58 = 0.0f;

// FUNCTION: GRACHTEN 0x00415a70
CChampionshipMenu::CChampionshipMenu()
{
}

// FUNCTION: GRACHTEN 0x00415a90
CString CChampionshipMenu::GetName()
{
    return IsOnScreen(SCREEN_CHAMPIONSHIP_MENU, SCREEN_CHAMPIONSHIP_CHARACTER_MENU, SCREEN_CHAMPIONSHIP_RACE, SCREEN_AWARD) ? "ChampMenu" : "QuickChampMenu";
}

// FUNCTION: GRACHTEN 0x00415af0
undefined4 CChampionshipMenu::GetHelpTextId()
{
    return IsOnScreen(SCREEN_CHAMPIONSHIP_MENU, SCREEN_CHAMPIONSHIP_CHARACTER_MENU, SCREEN_CHAMPIONSHIP_RACE, SCREEN_AWARD) ? 0x2725 : 0x2727;
}

// FUNCTION: GRACHTEN 0x00415b30
int CChampionshipMenu::GetBackChoice()
{
    return CHOICE_CHAMPIONSHIP_BACK;
}

// FUNCTION: GRACHTEN 0x00415b60
CChampionshipMenu::~CChampionshipMenu()
{
}

// name guessed
static inline MEPivotFocusCam* MenuCameraOf(const CMenuControlHolder& p_holder)
{
    return p_holder.m_unk0x00;
}

// Passing the temporary through this inline helper makes VC6 register its
// destructor before the virtual GetName call, as the exe does. name guessed
static inline const CString& ModelName(const CString& p_name)
{
    return p_name;
}

// Builds the menu's world: the camera's angle, one page with a model per
// championship and the menu control that shows it. The championships the
// profile does not have yet are drawn dark. name guessed
// FUNCTION: GRACHTEN 0x00415b70
void CChampionshipMenu::Open()
{
    CMenuModule::Open();
    m_unk0x44 = 0.7853982f; // pi / 4
    undefined4 saved = g_skipTextureLevels; // name guessed
    g_skipTextureLevels = 0;
    CMenuModuleUnk0x18::Page* page = new CMenuModuleUnk0x18::Page(g_stringTable.GetString(IsOnScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU, SCREEN_QUICK_RACE_TRACK_MENU, SCREEN_QUICK_RACE_CHARACTER_MENU, SCREEN_QUICK_RACE) ? 10066 : 10065), NULL); // name guessed
    CGameInfo* info = GetGameInfo(); // name guessed
    if (info) {
        std::vector<CGameInfoStrings*>& entries = *(std::vector<CGameInfoStrings*>*) &info->m_unk0x00; // name guessed
        for (unsigned int i = 0; i < entries.size(); i++) {
            CGameInfoStrings* entry = entries[i]; // name guessed
            if (entry) {
                bool owned = theApp.IsChampionshipUnlocked((unsigned long) entry); // name guessed
                MEModelControl* model = new MEModelControl(entry->m_unk0x04, entry->m_unk0x00); // name guessed
                m_unk0x3c->AddChild(model);
                if (!owned) {
                    model->VTable0x34((MEControlCallback) FUN_0041a040);
                }
                CMenuModuleUnk0x18::Item* item = new CMenuModuleUnk0x18::Item(i, entry->m_unk0x38, ModelName(model->GetName()), g_unk0x4eca58, true, NULL, NULL); // name guessed
                item->m_active = owned;
                page->AddItem(item);
            }
        }
    }
    g_skipTextureLevels = saved;

    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->VTable0x5c(0.003f);
        MEPivotFocusCam* p_control = (MEPivotFocusCam*) m_unk0x30.Get(); // name guessed
        p_control->VTable0x50(CThreeDwords(0.0f, 1.5f, 0.0f), 1);
        p_control = (MEPivotFocusCam*) m_unk0x30.Get(); // name guessed
        p_control->VTable0x58(CThreeDwords(), 1);
        m_unk0x30.m_unk0x00->VTable0x54(0.0f, true);
    }
    m_unk0x18 = new CMenuModuleUnk0x18((undefined4) m_unk0x3c, MenuCameraOf(m_unk0x30), page); // name guessed
    FUN_0041b400();
}

// The same code as CTrackMenu::Close (0x0041e350); the linker kept that copy.
void CChampionshipMenu::Close()
{
    FUN_0041b4c0();
    CMenuModule::Close();
}

// The same code as CTrackMenu::Animate (0x0041e780); the linker kept that copy.
void CChampionshipMenu::Animate()
{
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    CMenuModule::Animate();
}

// CGameInfo's member at 0x00 has the layout of a vector of pointers.
// names guessed
static inline CGameInfoStrings* FindChampionship(CGameInfo* p_info, int p_index)
{
    std::vector<CGameInfoStrings*>& entries = *(std::vector<CGameInfoStrings*>*) &p_info->m_unk0x00;
    for (unsigned int i = 0; i < entries.size(); i++) {
        CGameInfoStrings* entry = entries[i];
        if (entry && p_index == (int) i) {
            return entry;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00415e70
CGameInfoStrings* CChampionshipMenu::GetSelected()
{
    if (m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item) {
            std::vector<CGameInfoStrings*>& entries = *(std::vector<CGameInfoStrings*>*) &info->m_unk0x00;
            for (unsigned int i = 0; i < entries.size(); i++) {
                CGameInfoStrings* entry = entries[i]; // name guessed
                if (entry && item->m_index == (int) i) {
                    return entry;
                }
            }
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00415ec0
int CChampionshipMenu::GetChoice()
{
    CMenuModule::GetChoice();
    CMenuModuleUnk0x18::Item* active = m_unk0x18->m_unk0x30; // name guessed
    if (active && active->m_active && m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item && FindChampionship(info, item->m_index)) {
            SetState(6);
            return CHOICE_CHAMPIONSHIP_CHOSEN;
        }
    }
    return 0;
}
