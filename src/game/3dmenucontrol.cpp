#include "menu.h"

#include "engine/mescriptreader.h"

#include <tchar.h>

DECOMP_SIZE_ASSERT(CMenuModuleUnk0x18, 0x34)
DECOMP_SIZE_ASSERT(CMenuModuleUnk0x18::Page, 0x18)
DECOMP_SIZE_ASSERT(CMenuModuleUnk0x18::Item, 0x1c)

// GetCurrentItem's body, for the navigation functions that have it inlined.
inline CMenuModuleUnk0x18::Item* CMenuModuleUnk0x18::CurrentItem()
{
    if (m_unk0x04) {
        return m_unk0x20->Get(m_unk0x24);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004146c0
CMenuModuleUnk0x18::CMenuModuleUnk0x18(undefined4 p_unk0x08, MEPivotFocusCam* p_camera, const char* p_file) :
    m_unk0x04(false), m_unk0x08(p_unk0x08), m_unk0x0c(p_camera), m_unk0x10(0.0f, 0.0f, 0.0f), m_unk0x1c(NULL),
    m_unk0x24(0), m_unk0x30(NULL)
{
    if (p_unk0x08 && p_camera) {
        m_unk0x1c = new Page("no name", NULL);
        m_unk0x20 = m_unk0x1c;
        if (m_unk0x20 != NULL) {
            {
                MEScriptReader reader(p_file, 0, 1); // name guessed
                if (!reader.m_unk0x00) {
                    return;
                }
                if (m_unk0x1c->Read(reader)) {
                    m_unk0x04 = true;
                }
            }
            VTable0x00(CurrentItem(), true);
        }
    }
}

// FUNCTION: GRACHTEN 0x00414860
CMenuModuleUnk0x18::CMenuModuleUnk0x18(undefined4 p_unk0x08, MEPivotFocusCam* p_camera, Page* p_page) :
    m_unk0x04(false), m_unk0x08(p_unk0x08), m_unk0x0c(p_camera), m_unk0x10(0.0f, 0.0f, 0.0f), m_unk0x1c(p_page),
    m_unk0x20(p_page), m_unk0x24(0), m_unk0x28(1.0f), m_unk0x2c(false), m_unk0x30(NULL)
{
    if (p_unk0x08 && p_camera && p_page) {
        m_unk0x04 = true;
        VTable0x00(m_unk0x20->Get(m_unk0x24), true);
    }
}

// FUNCTION: GRACHTEN 0x004148e0
CMenuModuleUnk0x18::~CMenuModuleUnk0x18()
{
    m_unk0x08 = 0;
    m_unk0x0c = NULL;
    delete m_unk0x1c;
    m_unk0x1c = NULL;
}

// FUNCTION: GRACHTEN 0x00414920
void CMenuModuleUnk0x18::Previous()
{
    if (m_unk0x04) {
        VTable0x04(CurrentItem());
        if (--m_unk0x24 < 0) {
            m_unk0x24 = m_unk0x20->Count() - 1;
        }
        VTable0x00(CurrentItem(), false);
    }
}

// FUNCTION: GRACHTEN 0x004149d0
void CMenuModuleUnk0x18::Next()
{
    if (m_unk0x04) {
        VTable0x04(CurrentItem());
        if (++m_unk0x24 >= m_unk0x20->Count()) {
            m_unk0x24 = 0;
        }
        VTable0x00(CurrentItem(), false);
    }
}

// FUNCTION: GRACHTEN 0x00414a80
void CMenuModuleUnk0x18::Select()
{
    if (m_unk0x04) {
        Item* item = CurrentItem();
        VTable0x08(item);
        m_unk0x30 = item;
        if (item) {
            Page* page = item->m_unk0x18;
            if (page) {
                VTable0x04(item);
                m_unk0x20 = page;
                m_unk0x24 = 0;
                VTable0x00(CurrentItem(), false);
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00414b20
void CMenuModuleUnk0x18::GoBack()
{
    if (!m_unk0x04 || !m_unk0x20) {
        return;
    }
    Item* opener = m_unk0x20->m_unk0x00;
    if (!opener) {
        return;
    }
    Page* page = opener->m_unk0x14;
    if (!page) {
        return;
    }
    VTable0x0c(CurrentItem());
    VTable0x04(CurrentItem());
    m_unk0x24 = 0;
    m_unk0x20 = page;
    for (int i = 0; i < m_unk0x20->Count(); i++) {
        if (opener == m_unk0x20->Get(i)) {
            m_unk0x24 = i;
        }
    }
    VTable0x00(CurrentItem(), false);
}

// FUNCTION: GRACHTEN 0x00414c40
CMenuModuleUnk0x18::Item* CMenuModuleUnk0x18::GetCurrentItem() // name guessed
{
    if (m_unk0x04) {
        return m_unk0x20->Get(m_unk0x24);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00414c70
CMenuModuleUnk0x18::Page* CMenuModuleUnk0x18::GetPage() // name guessed
{
    if (!m_unk0x04) {
        return NULL;
    }
    return m_unk0x20;
}

// View of MEPivotFocusCam with MEVector3 in slot 0x58 so operator+ constructs
// directly in the argument slot without an extra copy. name guessed
class CPivotFocusCamView : public MECameraControl {
public:
    virtual bool VTable0x4c();
    virtual void VTable0x50(CThreeDwords p_focus, undefined4 p_unk);
    virtual void VTable0x54(float p_unk, bool p_both);
    virtual void VTable0x58(MEVector3 p_unk, bool p_now);
};

#pragma auto_inline(off) // the exe's constructor (0x00414860) calls this out of line at 0x004148ca;
// MSVC would otherwise inline the body into it and regress that function
// The item becomes current: its zoom becomes the camera's, and the light it
// names in the menu's container moves the camera's point of interest.
// name guessed
// FUNCTION: GRACHTEN 0x00414c80
void CMenuModuleUnk0x18::VTable0x00(Item* p_item, bool p_unk)
{
    if (p_item) {
        m_unk0x28 = p_item->m_unk0x10;
        m_unk0x2c = p_unk;
        MEControl* control = ((MEControl*) m_unk0x08)->FindByName(p_item->m_unk0x0c); // name guessed
        if (control) {
            MELightControl* light = (MELightControl*) control; // name guessed
#pragma inline_depth(0) // the exe calls MEVector3's operator+ out of line (0x00415a20)
            // Qualified call: the exe calls MELightControl::VTable0x44 directly, so the
            // directional light's override is not used here (see overnight notes).
            ((CPivotFocusCamView*) m_unk0x0c)->VTable0x58(light->MELightControl::VTable0x44() + m_unk0x10, p_unk);
#pragma inline_depth()
        }
    }
}
#pragma auto_inline(on)

// Both comparisons use the original fraction. Copying it to t before
// the upper test keeps that fraction on the stack.
// FUNCTION: GRACHTEN 0x00414ce0
void CMenuModuleUnk0x18::FUN_00414ce0()
{
    // The camera's angle from 10 to 35 degrees, as 0 to 1.
    float fraction = (m_unk0x0c->m_unk0xe4 - 0.17453292f) * 2.2918312f; // name guessed
    float t; // name guessed
    if (0.0f > fraction) {
        t = 0.0f;
    }
    else {
        t = fraction;
        if (1.0f < fraction) {
            t = 1.0f;
        }
    }
    float offset = m_unk0x2c ? 0.0f : t * -4.0f; // name guessed
    m_unk0x0c->VTable0x54(m_unk0x28 + offset, m_unk0x2c);
}

// A page with its title and the item that opens it. The byte the original
// stores at 0x08 is the copy of the vector's empty allocator, which the
// compiler keeps in the dead slot of p_parent.
// FUNCTION: GRACHTEN 0x00414d70
CMenuModuleUnk0x18::Page::Page(const CString& p_title, Item* p_parent) : m_unk0x00(p_parent), m_unk0x04(p_title)
{
}

inline CMenuModuleUnk0x18::Item::~Item()
{
    delete m_unk0x18;
    m_unk0x18 = NULL;
}

// Going through Items() keeps both vector::size calls in Item::Read when
// VC6 inlines this destructor on the submenu error path.
// FUNCTION: GRACHTEN 0x00414da0
CMenuModuleUnk0x18::Page::~Page()
{
    while (Count()) {
        Item* item = Items().back(); // name guessed
        delete item;
        Items().back() = NULL;
        Items().pop_back();
    }
}

// The menu file reader (Item::Read, 0x00415660) calls ~Item out of line
// (0x00415560), with ~Page inlined in that copy. This unused call keeps that
// shape in the build. name guessed
#pragma inline_depth(0)
void FUN_menu_item_dtor_holder(CMenuModuleUnk0x18::Item* p_item) // name guessed
{
    p_item->~Item();
}
#pragma inline_depth()

// Adds an item to the page and tells the item which page it is on; the menu
// builders call it for every entry. name guessed
// FUNCTION: GRACHTEN 0x00414eb0
void CMenuModuleUnk0x18::Page::AddItem(Item* p_item) // name guessed
{
    m_items.push_back(p_item);
    p_item->m_unk0x14 = this;
}

// Reads a page from a .mnu file: its title, then every ITEM between the
// braces. names guessed
// FUNCTION: GRACHTEN 0x00415070
bool CMenuModuleUnk0x18::Page::Read(MEScriptReader& p_reader)
{
    CString word; // name guessed
    if (!p_reader.NextLine()) {
        return false;
    }
    word = p_reader.GetWord(0);
    if (word != "MENU") {
        return false;
    }
    word = p_reader.GetWord(1);
    if (word != "{") {
        return false;
    }
    m_unk0x04 = p_reader.GetWord(2);
    if (!p_reader.NextLine()) {
        return false;
    }
    word = p_reader.GetWord(0);
    if (word != "ITEMS") {
        return false;
    }
    word = p_reader.GetWord(1);
    if (word != "{") {
        return false;
    }
    if (!p_reader.NextLine()) {
        return false;
    }
    while (p_reader.GetWord(0) == "ITEM") {
        Item* item = new Item(0, "no label", "no focus", 1.0f, true, NULL, NULL); // name guessed
        if (item) {
            item->m_unk0x14 = this;
            if (!item->Read(p_reader)) {
                return false;
            }
            AddItem(item);
            if (!p_reader.NextLine()) {
                return false;
            }
        }
    }
    if (p_reader.GetWord(0) != "}") {
        return false;
    }
    if (!p_reader.NextLine()) {
        return false;
    }
    if (p_reader.GetWord(0) != "}") {
        return false;
    }
    return true;
}

// One item of a menu page: its number, its two texts, a value, whether it is
// active, and the page it sits on and the page it opens. The menu builders
// news one per entry while they fill the 3D menu. name guessed
// FUNCTION: GRACHTEN 0x004154e0
CMenuModuleUnk0x18::Item::Item(int p_index, const CString& p_unk0x08, const CString& p_unk0x0c,
    float p_unk0x10, bool p_active, Page* p_unk0x14, Page* p_unk0x18) :
    m_index(p_index), m_active(p_active), m_unk0x08(p_unk0x08), m_unk0x0c(p_unk0x0c),
    m_unk0x10(p_unk0x10), m_unk0x14(p_unk0x14), m_unk0x18(p_unk0x18)
{
}

// Makes p_page the page p_item opens. name guessed
inline void SetOpener(CMenuModuleUnk0x18::Page* p_page, CMenuModuleUnk0x18::Item* p_item)
{
    p_page->m_unk0x00 = p_item;
    if (p_item) {
        p_item->m_unk0x18 = p_page;
    }
}

// Reads one ITEM of a page: its number, its two texts and its zoom. Without a
// seventh word on the line a page follows, the one this item opens.
// names guessed
// FUNCTION: GRACHTEN 0x00415660
bool CMenuModuleUnk0x18::Item::Read(MEScriptReader& p_reader)
{
    CString word; // name guessed
    word = p_reader.GetWord(0);
    if (word != "ITEM") {
        return false;
    }
    word = p_reader.GetWord(1);
    if (word != "{") {
        return false;
    }
    m_index = p_reader.GetInt(2);
    m_unk0x08 = p_reader.GetWord(3);
    m_unk0x0c = p_reader.GetWord(4);
    m_unk0x10 = p_reader.GetFloat(5);
    word = p_reader.GetWord(6);
    if (word == g_unk0x520028) {
        m_unk0x18 = new Page("submenu", this);
        if (!m_unk0x18) {
            return false;
        }
        SetOpener(m_unk0x18, this);
        if (!m_unk0x18->Read(p_reader)) {
            delete m_unk0x18;
            m_unk0x18 = NULL;
            return false;
        }
        if (!p_reader.NextLine()) {
            return false;
        }
        word = p_reader.GetWord(0);
    }
    if (word != "}") {
        return false;
    }
    return true;
}
