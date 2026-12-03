#include "engine/medialog.h"

// Control IDs of the dialog. names guessed
static const int IDOK_VIDEO = 0x3f3;
static const int IDCANCEL_VIDEO = 0x3f4;

// The order of the items of one list; the dialog sorts them with it.
// names guessed
// FUNCTION: GRACHTEN 0x0049a550
bool MEVideoListItem::operator<(const MEVideoListItem& p_other) const // name guessed
{
    if (m_unk0x04 == p_other.m_unk0x04) {
        return m_unk0x08 < p_other.m_unk0x08;
    }
    return m_unk0x04 < p_other.m_unk0x04;
}

// Whether two items of a list are the same. name guessed
// FUNCTION: GRACHTEN 0x0049a580
bool MEVideoListItem::operator==(const MEVideoListItem& p_other) const // name guessed
{
    return m_unk0x04 == p_other.m_unk0x04 && m_unk0x08 == p_other.m_unk0x08;
}

// Nothing decompiled sorts or searches a list of items yet; these take the
// addresses of the two operators so the linker keeps the out-of-line copies
// the original obj had (docs/COMPILER.md). Delete them once the function at
// 0x0049afc0 is decompiled.
static bool (MEVideoListItem::*const g_itemLess)(const MEVideoListItem&) const =
    &MEVideoListItem::operator<;
static bool (MEVideoListItem::*const g_itemSame)(const MEVideoListItem&) const =
    &MEVideoListItem::operator==;

// FUNCTION: GRACHTEN 0x0049a7f0
MEVideoListEntry::MEVideoListEntry(int p_id, const char* p_name) : m_unk0x00(p_name), m_unk0x04(p_id)
{
}

// STUB: GRACHTEN 0x0049a820
MEVideoDialog::MEVideoDialog(HWND p_parent, undefined4 p_b) : MEDialog(0, 0, 0, 0)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0049aee0
MEVideoDialog::~MEVideoDialog()
{
}

// FUNCTION: GRACHTEN 0x0049c9e0
void MEVideoDialog::VTable0x10(int p_id)
{
    if (p_id == 0x3f0) {
        m_unk0x5c = GetSliderPos(0x3f0);
        SetItemText(0x3f1, m_list[m_unk0x50].m_unk0x08[m_unk0x54].m_unk0x1c[m_unk0x58].m_items[m_unk0x5c].m_name);
    }
}

// FUNCTION: GRACHTEN 0x0049ca40
void MEVideoDialog::VTable0x0c(int p_id)
{
    if (p_id == 0x3f2) {
        bool checked = IsItemEnabled(0x3f2) && IsChecked(0x3f2);
        EnableItem(0x3ee, !checked);
        EnableItem(0x3f0, !checked);
        EnableItem(0x3f1, !checked);
    }
}

// FUNCTION: GRACHTEN 0x0049cab0
void MEVideoDialog::VTable0x04(int p_id)
{
    switch (p_id) {
    case IDOK_VIDEO:
        FUN_0049cd90();
        End(1);
        break;
    case IDCANCEL_VIDEO:
        End(0);
        break;
    }
}

// STUB: GRACHTEN 0x0049cae0
int MEVideoDialog::Run()
{
    // TODO
    return 0;
}

// STUB: GRACHTEN 0x0049cd90
void MEVideoDialog::FUN_0049cd90()
{
    // TODO
}
