/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"

#include "engine/mescriptreader.h"

#include <tchar.h>

DECOMP_SIZE_ASSERT(C3DMenuControl, 0x34)
DECOMP_SIZE_ASSERT(C3DMenuControl::Page, 0x18)
DECOMP_SIZE_ASSERT(C3DMenuControl::Item, 0x1c)

// GetCurrentItem's body, for the navigation functions that have it inlined.
inline C3DMenuControl::Item* C3DMenuControl::CurrentItem()
{
    if (m_ready) {
        return m_page->Get(m_index);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004146c0
C3DMenuControl::C3DMenuControl(undefined4 p_container, MEPivotFocusCam* p_camera, const char* p_file) :
    m_ready(false), m_container(p_container), m_camera(p_camera), m_focusOffset(0.0f, 0.0f, 0.0f), m_firstPage(NULL),
    m_index(0), m_selectedItem(NULL)
{
    if (p_container && p_camera) {
        m_firstPage = new Page("no name", NULL);
        m_page = m_firstPage;
        if (m_page != NULL) {
            {
                MEScriptReader reader(p_file, 0, 1); // name guessed
                if (!reader.m_ok) {
                    return;
                }
                if (m_firstPage->Read(reader)) {
                    m_ready = true;
                }
            }
            ShowItem(CurrentItem(), true);
        }
    }
}

// FUNCTION: GRACHTEN 0x00414860
C3DMenuControl::C3DMenuControl(undefined4 p_container, MEPivotFocusCam* p_camera, Page* p_page) :
    m_ready(false), m_container(p_container), m_camera(p_camera), m_focusOffset(0.0f, 0.0f, 0.0f), m_firstPage(p_page),
    m_page(p_page), m_index(0), m_distance(1.0f), m_now(false), m_selectedItem(NULL)
{
    if (p_container && p_camera && p_page) {
        m_ready = true;
        ShowItem(m_page->Get(m_index), true);
    }
}

// FUNCTION: GRACHTEN 0x004148e0
C3DMenuControl::~C3DMenuControl()
{
    m_container = 0;
    m_camera = NULL;
    delete m_firstPage;
    m_firstPage = NULL;
}

// FUNCTION: GRACHTEN 0x00414920
void C3DMenuControl::Previous()
{
    if (m_ready) {
        OnLeave(CurrentItem());
        if (--m_index < 0) {
            m_index = m_page->Count() - 1;
        }
        ShowItem(CurrentItem(), false);
    }
}

// FUNCTION: GRACHTEN 0x004149d0
void C3DMenuControl::Next()
{
    if (m_ready) {
        OnLeave(CurrentItem());
        if (++m_index >= m_page->Count()) {
            m_index = 0;
        }
        ShowItem(CurrentItem(), false);
    }
}

// FUNCTION: GRACHTEN 0x00414a80
void C3DMenuControl::Select()
{
    if (m_ready) {
        Item* item = CurrentItem();
        OnSelect(item);
        m_selectedItem = item;
        if (item) {
            Page* page = item->m_subPage;
            if (page) {
                OnLeave(item);
                m_page = page;
                m_index = 0;
                ShowItem(CurrentItem(), false);
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x00414b20
void C3DMenuControl::GoBack()
{
    if (!m_ready || !m_page) {
        return;
    }
    Item* opener = m_page->m_opener;
    if (!opener) {
        return;
    }
    Page* page = opener->m_page;
    if (!page) {
        return;
    }
    OnBack(CurrentItem());
    OnLeave(CurrentItem());
    m_index = 0;
    m_page = page;
    for (int i = 0; i < m_page->Count(); i++) {
        if (opener == m_page->Get(i)) {
            m_index = i;
        }
    }
    ShowItem(CurrentItem(), false);
}

// FUNCTION: GRACHTEN 0x00414c40
C3DMenuControl::Item* C3DMenuControl::GetCurrentItem() // name guessed
{
    if (m_ready) {
        return m_page->Get(m_index);
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x00414c70
C3DMenuControl::Page* C3DMenuControl::GetPage() // name guessed
{
    if (!m_ready) {
        return NULL;
    }
    return m_page;
}

// View of MEPivotFocusCam with MEVector3 in slot 0x58 so operator+ constructs
// directly in the argument slot without an extra copy. name guessed
class CPivotFocusCamView : public MECameraControl {
public:
    virtual bool VTable0x4c();
    virtual void SetFocus(CThreeDwords p_focus, undefined4 p_now);
    virtual void SetDistance(float p_distance, bool p_both);
    virtual void SetPivot(MEVector3 p_pivot, bool p_now);
};

#pragma auto_inline(off) // the exe's constructor (0x00414860) calls this out of line at 0x004148ca;
// MSVC would otherwise inline the body into it and regress that function
// The item becomes current: its zoom becomes the camera's, and the light it
// names in the menu's container moves the camera's point of interest.
// name guessed
// FUNCTION: GRACHTEN 0x00414c80
void C3DMenuControl::ShowItem(Item* p_item, bool p_now)
{
    if (p_item) {
        m_distance = p_item->m_distance;
        m_now = p_now;
        MEControl* control = ((MEControl*) m_container)->FindByName(p_item->m_focus); // name guessed
        if (control) {
            MELightControl* light = (MELightControl*) control; // name guessed
#pragma inline_depth(0) // the exe calls MEVector3's operator+ out of line (0x00415a20)
            // Qualified call: the exe calls MELightControl::GetLightPosition directly, so the
            // directional light's override is not used here (see overnight notes).
            ((CPivotFocusCamView*) m_camera)->SetPivot(light->MELightControl::GetLightPosition() + m_focusOffset, p_now);
#pragma inline_depth()
        }
    }
}
#pragma auto_inline(on)

// Both comparisons use the original fraction. Copying it to t before
// the upper test keeps that fraction on the stack.
// FUNCTION: GRACHTEN 0x00414ce0
void C3DMenuControl::UpdateCamera()
{
    // The camera's angle from 10 to 35 degrees, as 0 to 1.
    float fraction = (m_camera->m_turnSpeed - 0.17453292f) * 2.2918312f; // name guessed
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
    float offset = m_now ? 0.0f : t * -4.0f; // name guessed
    m_camera->SetDistance(m_distance + offset, m_now);
}

// A page with its title and the item that opens it. The byte the original
// stores at 0x08 is the copy of the vector's empty allocator, which the
// compiler keeps in the dead slot of p_parent.
// FUNCTION: GRACHTEN 0x00414d70
C3DMenuControl::Page::Page(const CString& p_title, Item* p_parent) : m_opener(p_parent), m_title(p_title)
{
}

inline C3DMenuControl::Item::~Item()
{
    delete m_subPage;
    m_subPage = NULL;
}

// Going through Items() keeps both vector::size calls in Item::Read when
// VC6 inlines this destructor on the submenu error path.
// FUNCTION: GRACHTEN 0x00414da0
C3DMenuControl::Page::~Page()
{
    while (Count()) {
        Item* item = Items().back(); // name guessed
        delete item;
        Items().back() = NULL;
        Items().pop_back();
    }
}

// Adds an item to the page and tells the item which page it is on; the menu
// builders call it for every entry. name guessed
// FUNCTION: GRACHTEN 0x00414eb0
void C3DMenuControl::Page::AddItem(Item* p_item) // name guessed
{
    m_items.push_back(p_item);
    p_item->m_page = this;
}

// Reads a page from a .mnu file: its title, then every ITEM between the
// braces. names guessed
// FUNCTION: GRACHTEN 0x00415070
bool C3DMenuControl::Page::Read(MEScriptReader& p_reader)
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
    m_title = p_reader.GetWord(2);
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
            item->m_page = this;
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
C3DMenuControl::Item::Item(int p_index, const CString& p_label, const CString& p_focus,
    float p_distance, bool p_active, Page* p_page, Page* p_subPage) :
    m_index(p_index), m_active(p_active), m_label(p_label), m_focus(p_focus),
    m_distance(p_distance), m_page(p_page), m_subPage(p_subPage)
{
}

// Makes p_page the page p_item opens. name guessed
inline void SetOpener(C3DMenuControl::Page* p_page, C3DMenuControl::Item* p_item)
{
    p_page->m_opener = p_item;
    if (p_item) {
        p_item->m_subPage = p_page;
    }
}

// Reads one ITEM of a page: its number, its two texts and its zoom. Without a
// seventh word on the line a page follows, the one this item opens.
// names guessed
// FUNCTION: GRACHTEN 0x00415660
bool C3DMenuControl::Item::Read(MEScriptReader& p_reader)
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
    m_label = p_reader.GetWord(3);
    m_focus = p_reader.GetWord(4);
    m_distance = p_reader.GetFloat(5);
    word = p_reader.GetWord(6);
    if (word == "") {
        m_subPage = new Page("submenu", this);
        if (!m_subPage) {
            return false;
        }
        SetOpener(m_subPage, this);
        if (!m_subPage->Read(p_reader)) {
            delete m_subPage;
            m_subPage = NULL;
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
