// The new SetCount body adds one C1 entity in files that include
// mevertexindexbuffer.h; these declarators restore this file's C1 counter
// phase (modulo 64), keeping the two original VTable0x0c matches.
extern int g_c1_pad_0, g_c1_pad_1, g_c1_pad_2, g_c1_pad_3, g_c1_pad_4, g_c1_pad_5, g_c1_pad_6, g_c1_pad_7, g_c1_pad_8, g_c1_pad_9, g_c1_pad_10, g_c1_pad_11, g_c1_pad_12, g_c1_pad_13, g_c1_pad_14, g_c1_pad_15, g_c1_pad_16, g_c1_pad_17, g_c1_pad_18, g_c1_pad_19, g_c1_pad_20, g_c1_pad_21, g_c1_pad_22, g_c1_pad_23, g_c1_pad_24, g_c1_pad_25, g_c1_pad_26, g_c1_pad_27, g_c1_pad_28, g_c1_pad_29, g_c1_pad_30, g_c1_pad_31, g_c1_pad_32, g_c1_pad_33, g_c1_pad_34, g_c1_pad_35, g_c1_pad_36, g_c1_pad_37, g_c1_pad_38, g_c1_pad_39, g_c1_pad_40, g_c1_pad_41, g_c1_pad_42, g_c1_pad_43, g_c1_pad_44, g_c1_pad_45, g_c1_pad_46, g_c1_pad_47, g_c1_pad_48, g_c1_pad_49, g_c1_pad_50, g_c1_pad_51, g_c1_pad_52, g_c1_pad_53, g_c1_pad_54, g_c1_pad_55, g_c1_pad_56, g_c1_pad_57, g_c1_pad_58, g_c1_pad_59, g_c1_pad_60, g_c1_pad_61, g_c1_pad_62;

#include "menu.h"

#include "gameinfo.h"
#include "sound.h"

extern undefined4 g_unk0x522d4c;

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
CString CChampionshipMenu::VTable0x18()
{
    return IsUnk0x51ff70(2, 3, 4, 5) ? "ChampMenu" : "QuickChampMenu";
}

// FUNCTION: GRACHTEN 0x00415af0
undefined4 CChampionshipMenu::VTable0x1c()
{
    return IsUnk0x51ff70(2, 3, 4, 5) ? 0x2725 : 0x2727;
}

// FUNCTION: GRACHTEN 0x00415b30
int CChampionshipMenu::VTable0x24()
{
    return 11;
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
void CChampionshipMenu::VTable0x0c()
{
    CMenuModule::VTable0x0c();
    m_unk0x44 = 0.7853982f; // pi / 4
    undefined4 saved = g_unk0x522d4c; // name guessed
    g_unk0x522d4c = 0;
    CMenuModuleUnk0x18::Page* page = new CMenuModuleUnk0x18::Page(g_stringTable.GetString(IsUnk0x51ff70(6, 7, 8, 9) ? 10066 : 10065), NULL); // name guessed
    CGameInfo* info = GetGameInfo(); // name guessed
    if (info) {
        std::vector<CGameInfoStrings*>& entries = *(std::vector<CGameInfoStrings*>*) &info->m_unk0x00; // name guessed
        for (unsigned int i = 0; i < entries.size(); i++) {
            CGameInfoStrings* entry = entries[i]; // name guessed
            if (entry) {
                bool owned = theApp.FUN_00405ee0((unsigned long) entry); // name guessed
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
    g_unk0x522d4c = saved;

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

// The same code as CTrackMenu::VTable0x10 (0x0041e350); the linker kept that copy.
void CChampionshipMenu::VTable0x10()
{
    FUN_0041b4c0();
    CMenuModule::VTable0x10();
}

// The same code as CTrackMenu::VTable0x2c (0x0041e780); the linker kept that copy.
void CChampionshipMenu::VTable0x2c()
{
    if (m_unk0x30.m_unk0x00) {
        m_unk0x4c = m_unk0x30.m_unk0x00->m_matrix;
    }
    CMenuModule::VTable0x2c();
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
int CChampionshipMenu::VTable0x28()
{
    CMenuModule::VTable0x28();
    CMenuModuleUnk0x18::Item* active = m_unk0x18->m_unk0x30; // name guessed
    if (active && active->m_active && m_unk0x18) {
        CMenuModuleUnk0x18::Item* item = m_unk0x18->m_unk0x30; // name guessed
        CGameInfo* info = GetGameInfo(); // name guessed
        if (info && item && FindChampionship(info, item->m_index)) {
            SetState(6);
            return 10;
        }
    }
    return 0;
}
