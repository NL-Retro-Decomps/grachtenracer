/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <afxwin.h>
#include <objbase.h>

#include "engine/medialog.h"
#include "engine/med3denum.h"
#include "engine/megenesisdrivers.h"
#include "game/sound.h"

#include <algorithm>
#include <map>

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The modes map of
// AddDirect3DEntry builds its tree with it; the exe folded its tree's
// constructor into the string table's (0x0049e3e0).
template<>
inline void _Tree<int, pair<const int, vector<MEVideoListItem> >, map<int, vector<MEVideoListItem>, less<int>, allocator<vector<MEVideoListItem> > >::_Kfn,
    less<int>, allocator<vector<MEVideoListItem> > >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// Control IDs of the dialog.
static const int IDOK_VIDEO = 0x3f3;
static const int IDCANCEL_VIDEO = 0x3f4;

// The order of the items of one list; the dialog sorts them with it.
// FUNCTION: GRACHTEN 0x0049a550
bool MEVideoListItem::operator<(const MEVideoListItem& p_other) const
{
    if (m_width == p_other.m_width) {
        return m_height < p_other.m_height;
    }
    return m_width < p_other.m_width;
}

// Whether two items of a list are the same mode.
// FUNCTION: GRACHTEN 0x0049a580
bool MEVideoListItem::operator==(const MEVideoListItem& p_other) const
{
    return m_width == p_other.m_width && m_height == p_other.m_height;
}

// The name of one bit depth, as the dialog's list of depths shows it.
// FUNCTION: GRACHTEN 0x0049a5b0
MEVideoListDepth::MEVideoListDepth(int p_bits)
    : m_bits(p_bits)
{
    switch (p_bits) {
    case 8:
        m_name = g_stringTable.GetString(113);
        break;
    case 15:
        m_name = g_stringTable.GetString(114);
        break;
    case 16:
        m_name = g_stringTable.GetString(115);
        break;
    case 24:
        m_name = g_stringTable.GetString(116);
        break;
    case 32:
        m_name = g_stringTable.GetString(117);
        break;
    default:
        m_name.Format(g_stringTable.GetString(118), p_bits);
    }
}

// FUNCTION: GRACHTEN 0x0049a6b0
int MEVideoListDepth::FindItem(int p_width, int p_height)
{
    unsigned int i;
    for (i = 0; i < m_items.size(); i++) {
        if (m_items[i].m_width == p_width && m_items[i].m_height == p_height) {
            return i;
        }
    }
    for (i = 0; i < m_items.size(); i++) {
        if (m_items[i].m_width == 640 && m_items[i].m_height == 480) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: GRACHTEN 0x0049a760
MEVideoListDevice::MEVideoListDevice(const char* p_name, bool p_canBeWindowed, const GUID& p_device, const char* p_glLibrary)
    : m_name(p_name), m_canBeWindowed(p_canBeWindowed), m_device(p_device), m_glLibrary(p_glLibrary)
{
}

// FUNCTION: GRACHTEN 0x0049a7f0
MEVideoListEntry::MEVideoListEntry(int p_api, const char* p_name) : m_name(p_name), m_api(p_api)
{
}

// Collects the devices and modes the bits of p_apis ask for, drops the
// lists that came out empty, and builds the controls.
// FUNCTION: GRACHTEN 0x0049a820
MEVideoDialog::MEVideoDialog(HWND p_parent, int p_apis)
    : MEDialog(p_parent, 300, 330, g_stringTable.GetString(100)), m_entryIndex(0), m_deviceIndex(0), m_depthIndex(0), m_modeIndex(0)
{
    CWaitCursor wait;
    if ((p_apis & 1) && MED3D::IsDirectDraw7Available()) {
        AddDirect3DEntry();
    }
    if (p_apis & 2) {
        AddOpenGLEntry();
    }
    if (p_apis & 4) {
        AddSoftwareEntry();
    }
    if (p_apis & 8) {
        AddGDIEntry();
    }

    for (unsigned int i = 0; i < m_list.size(); i++) {
        std::vector<MEVideoListDevice>& devices = m_list[i].m_devices;
        for (unsigned int j = 0; j < devices.size(); j++) {
            std::vector<MEVideoListDepth>& depths = devices[j].m_depths;
            for (unsigned int k = 0; k < depths.size(); k++) {
                if (depths[k].m_items.size() == 0) {
                    depths.erase(depths.begin() + k);
                    k--;
                }
            }
            if (depths.size() == 0) {
                devices.erase(devices.begin() + j);
                j--;
            }
        }
        if (devices.size() == 0) {
            m_list.erase(m_list.begin() + i);
            i--;
        }
    }

    // Each row has an 18-pixel label above its control.
    int y = 15;
    CreateLabel(0x3e8, 15, y, 270, 18, false, g_stringTable.GetString(101));
    CreateComboBox(0x3e9, 15, y + 18, 270, 100);
    FillNames(0x3e9, m_list);
    y += 48;
    CreateLabel(0x3ea, 15, y, 270, 18, false, g_stringTable.GetString(102));
    CreateComboBox(0x3eb, 15, y + 18, 270, 100);
    FillNames(0x3eb, m_list[0].m_devices);
    y += 48;
    CreateLabel(0x3ed, 15, y, 270, 18, false, g_stringTable.GetString(103));
    CreateComboBox(0x3ee, 15, y + 18, 270, 100);
    FillNames(0x3ee, m_list[0].m_devices[0].m_depths);
    y += 48;
    CreateLabel(0x3ef, 15, y, 270, 18, false, g_stringTable.GetString(104));
    CreateSlider(0x3f0, 15, y + 18, 270, 30);
    CreateLabel(0x3f1, 15, y + 48, 270, 18, true, "x");
    if (p_apis & 0x10) {
        CreateCheckBox(0x3f2, 15, 240, 270, 18, g_stringTable.GetString(105));
    }
    CreateButton(0x3f3, 15, 273, 80, 20, g_stringTable.GetString(0));
    CreateButton(0x3f4, 205, 273, 80, 20, g_stringTable.GetString(1));
}

// FUNCTION: GRACHTEN 0x0049aee0
MEVideoDialog::~MEVideoDialog()
{
}

void SortVideoDepths(MEVideoListDepth* p_first, MEVideoListDepth* p_last); // below

// Sorts the sizes of one depth the way SortVideoDepths sorts the depths.
inline void SortVideoItems(MEVideoListItem* p_first, MEVideoListItem* p_last)
{
    if (p_last - p_first <= 1) {
        return;
    }
    MEVideoListItem* first = p_first;
    MEVideoListItem* last = p_last - 1;
    MEVideoListItem* high = p_last - 1;
    while (first < high) {
        MEVideoListItem* swap = NULL;
        MEVideoListItem* it;
        for (it = first; it < high; it++) {
            if (it[1] < it[0]) {
                std::swap(it[0], it[1]);
                swap = it;
            }
        }
        high = swap;
        swap = last;
        for (it = high; it > first; it--) {
            if (it[0] < it[-1]) {
                std::swap(it[-1], it[0]);
                swap = it;
            }
        }
        first = swap;
    }
}

// Adds entry 0 to the list: one device per DirectDraw driver, with the sizes
// of the modes its Direct3D 7 devices offer, by bit depth and sorted; the
// device's check box is set when one of them is hardware.
// FUNCTION: GRACHTEN 0x0049afc0
void MEVideoDialog::AddDirect3DEntry()
{
    MEVideoListEntry entry(0, g_stringTable.GetString(0x6a));
    EnumerateDevices();
    for (DdDriverData* driver = GetFirstDriver(); driver; driver = driver->m_next) {
        const GUID* guid = driver->m_pGUID ? driver->m_pGUID : &GUID_NULL;
        MEVideoListDevice device(driver->m_description, false, *guid, "");
        std::map<int, std::vector<MEVideoListItem> > modes;
        for (DdDeviceData* d3d = driver->m_firstDevice; d3d; d3d = d3d->m_next) {
            if (!d3d->m_hardware) {
                continue;
            }
            if (d3d->m_canBeWindowed) {
                device.m_canBeWindowed = true;
            }
            for (DdModeData* mode = d3d->m_firstMode; mode; mode = mode->m_next) {
                std::vector<MEVideoListItem>& items = modes[mode->m_desc.ddpfPixelFormat.dwRGBBitCount];
                MEVideoListItem item(mode->m_desc.dwWidth, mode->m_desc.dwHeight);
                if (std::find(items.begin(), items.end(), item) == items.end()) {
                    items.push_back(item);
                }
            }
        }
        for (std::map<int, std::vector<MEVideoListItem> >::iterator it = modes.begin(); it != modes.end(); ++it) {
            MEVideoListDepth depth((*it).first);
            depth.m_items = (*it).second;
            SortVideoItems(depth.m_items.begin(), depth.m_items.end());
            device.m_depths.push_back(depth);
        }
        SortVideoDepths(device.m_depths.begin(), device.m_depths.end());
        entry.m_devices.push_back(device);
    }
    FreeDriverList();
    m_list.push_back(entry);
}

// Adds entry 2 to the list: the system's OpenGL (opengl32.dll) in 16 and
// 32 bits and the 3dfx one (3dfxogl.dll) in 16 bits, each from 320 by 240
// to 1280 by 1024.
// FUNCTION: GRACHTEN 0x0049b860
void MEVideoDialog::AddOpenGLEntry()
{
    std::vector<MEVideoListItem> items;
    items.push_back(MEVideoListItem(320, 240));
    items.push_back(MEVideoListItem(640, 480));
    items.push_back(MEVideoListItem(800, 600));
    items.push_back(MEVideoListItem(1024, 768));
    items.push_back(MEVideoListItem(1280, 1024));
    std::vector<MEVideoListDepth> depths;
    depths.push_back(MEVideoListDepth(16));
    depths.back().m_items = items;
    depths.push_back(MEVideoListDepth(32));
    depths.back().m_items = items;
    std::vector<MEVideoListDevice> devices;
    devices.push_back(MEVideoListDevice(g_stringTable.GetString(0x6f), true, GUID_NULL, "opengl32.dll"));
    devices.back().m_depths = depths;
    devices.push_back(MEVideoListDevice(g_stringTable.GetString(0x70), false, GUID_NULL, "3dfxogl.dll"));
    depths.pop_back();
    devices.back().m_depths = depths;
    MEVideoListEntry entry(2, g_stringTable.GetString(0x6b));
    entry.m_devices = devices;
    m_list.push_back(entry);
}

// Bit 4 of the constructor's p_apis: entry 3, the Genesis software drivers,
// with every screen size their sub-drivers offer in 16 bits. A mode of -1 by
// -1 means the driver can draw in a window; then 320 by 240 stands in when
// there is no other size.
// FUNCTION: GRACHTEN 0x0049be40
void MEVideoDialog::AddSoftwareEntry()
{
    bool windowed = false;
    MEGenesisDriverList drivers;
    drivers.Load("SoftDrv2.dll");
    drivers.Load("SoftDrv.dll");
    std::vector<MEVideoListItem> items;
    for (std::list<MEGenesisDriverInfo*>::iterator driver = drivers.m_drivers.begin(); driver != drivers.m_drivers.end(); driver++) {
        for (std::list<MEGenesisMode*>::iterator it = (*driver)->m_modes.begin(); it != (*driver)->m_modes.end(); it++) {
            if ((*it)->m_width == -1 && (*it)->m_height == -1) {
                windowed = true;
            } else {
                MEVideoListItem item((*it)->m_width, (*it)->m_height);
                if (std::find(items.begin(), items.end(), item) == items.end()) {
                    items.push_back(item);
                }
            }
        }
    }
    if (items.empty() && windowed) {
        items.push_back(MEVideoListItem(320, 240));
    }
    std::vector<MEVideoListDepth> depths;
    depths.push_back(MEVideoListDepth(16));
    depths.back().m_items = items;
    std::vector<MEVideoListDevice> devices;
    devices.push_back(MEVideoListDevice(g_stringTable.GetString(0x6e), windowed, GUID_NULL, ""));
    devices.back().m_depths = depths;
    MEVideoListEntry entry(3, g_stringTable.GetString(0x6c));
    entry.m_devices = devices;
    m_list.push_back(entry);
}

// Prefer the requested bit depth, then 16, then the first entry.
static inline int FindDepth(const MEVideoListDevice* p_mode, int p_bits)
{
    unsigned int i;
    for (i = 0; i < p_mode->m_depths.size(); i++) {
        if (p_mode->m_depths[i].m_bits == p_bits) {
            return i;
        }
    }
    for (i = 0; i < p_mode->m_depths.size(); i++) {
        if (p_mode->m_depths[i].m_bits == 16) {
            return i;
        }
    }
    return 0;
}

inline MEVideoListItem::MEVideoListItem(int p_width, int p_height) : m_width(p_width), m_height(p_height)
{
    m_name.Format(g_stringTable.GetString(0x77), p_width, p_height);
}

// Adds entry 4 to the list: one device without a GUID, named by text 0x6e,
// that draws in 16 bits at 320 by 240, 640 by 480 and 800 by 600. The
// constructor calls it.
// FUNCTION: GRACHTEN 0x0049c380
void MEVideoDialog::AddGDIEntry()
{
    std::vector<MEVideoListItem> items;
    items.push_back(MEVideoListItem(320, 240));
    items.push_back(MEVideoListItem(640, 480));
    items.push_back(MEVideoListItem(800, 600));
    std::vector<MEVideoListDepth> depths;
    depths.push_back(MEVideoListDepth(16));
    depths.back().m_items = items;
    std::vector<MEVideoListDevice> devices;
    devices.push_back(MEVideoListDevice(g_stringTable.GetString(0x6e), true, GUID_NULL, ""));
    devices.back().m_depths = depths;
    MEVideoListEntry entry(4, g_stringTable.GetString(0x6d));
    entry.m_devices = devices;
    m_list.push_back(entry);
}

// A list changed: fills the lists below it, keeping the depth and the screen
// size of the old choice where it can (else 16 bits and 640 by 480), and
// moves the slider.
// FUNCTION: GRACHTEN 0x0049c7f0
void MEVideoDialog::OnComboBox(int p_id)
{
    MEVideoListEntry* entry = &m_list[m_entryIndex];
    MEVideoListDevice* mode = &entry->m_devices[m_deviceIndex];
    MEVideoListDepth* depth = &mode->m_depths[m_depthIndex];
    MEVideoListItem* item = &depth->m_items[m_modeIndex];

    switch (p_id) {
    case 0x3e9:
        m_entryIndex = GetComboSelection(0x3e9);
        entry = &m_list[m_entryIndex];
        FillNames(0x3eb, entry->m_devices);
        // fall through
    case 0x3eb: {
        m_deviceIndex = GetComboSelection(0x3eb);
        mode = &entry->m_devices[m_deviceIndex];
        FillNames(0x3ee, mode->m_depths);
        SetComboSelection(0x3ee, FindDepth(mode, depth->m_bits));
        EnableItem(0x3f2, mode->m_canBeWindowed);
        OnCheckBox(0x3f2);
    }
        // fall through
    case 0x3ee:
        m_depthIndex = GetComboSelection(0x3ee);
        depth = &mode->m_depths[m_depthIndex];
        SetupSlider(0x3f0, 0, depth->m_items.size() - 1, 1);
        SetSliderPos(0x3f0, depth->FindItem(item->m_width, item->m_height));
        OnSlider(0x3f0);
        break;
    }
}

// FUNCTION: GRACHTEN 0x0049c9e0
void MEVideoDialog::OnSlider(int p_id)
{
    if (p_id == 0x3f0) {
        m_modeIndex = GetSliderPos(0x3f0);
        SetItemText(0x3f1, m_list[m_entryIndex].m_devices[m_deviceIndex].m_depths[m_depthIndex].m_items[m_modeIndex].m_name);
    }
}

// FUNCTION: GRACHTEN 0x0049ca40
void MEVideoDialog::OnCheckBox(int p_id)
{
    if (p_id == 0x3f2) {
        bool checked = IsItemEnabled(0x3f2) && IsChecked(0x3f2);
        EnableItem(0x3ee, !checked);
        EnableItem(0x3f0, !checked);
        EnableItem(0x3f1, !checked);
    }
}

// FUNCTION: GRACHTEN 0x0049cab0
void MEVideoDialog::OnButton(int p_id)
{
    switch (p_id) {
    case IDOK_VIDEO:
        KeepChoices();
        End(1);
        break;
    case IDCANCEL_VIDEO:
        End(0);
        break;
    }
}

// Restore each combo selection before filling the one below it. The wait
// cursor ends before the dialog's message loop starts.
// FUNCTION: GRACHTEN 0x0049cae0
int MEVideoDialog::Run()
{
    {
        CWaitCursor wait;
        SetComboSelection(0x3e9, 0);
        unsigned int i;
        for (i = 0; i < m_list.size(); i++) {
            if (m_list[i].m_api == m_config.m_api) {
                SetComboSelection(0x3e9, i);
                break;
            }
        }
        OnComboBox(0x3e9);

        MEVideoListEntry* entry = &m_list[GetComboSelection(0x3e9)];
        SetComboSelection(0x3eb, 0);
        for (i = 0; i < entry->m_devices.size(); i++) {
            if (entry->m_devices[i].m_device == m_config.m_device &&
                entry->m_devices[i].m_glLibrary == m_config.m_glLibrary) {
                SetComboSelection(0x3eb, i);
                break;
            }
        }
        OnComboBox(0x3eb);

        MEVideoListDevice* mode = &entry->m_devices[GetComboSelection(0x3eb)];
        SetComboSelection(0x3ee, FindDepth(mode, m_config.m_bitDepth));
        OnComboBox(0x3ee);

        MEVideoListDepth* depth = &mode->m_depths[GetComboSelection(0x3ee)];
        SetSliderPos(0x3f0, depth->FindItem(m_config.m_width, m_config.m_height));
        OnSlider(0x3f0);
        SetCheck(0x3f2, m_config.m_windowed);
        OnCheckBox(0x3f2);
    }
    return MEDialog::Run();
}

// Copies the mode the sliders point at into the dialog's display config; the
// check box 0x3f2 asks for the standard 640 by 480 mode.
// FUNCTION: GRACHTEN 0x0049cd90
void MEVideoDialog::KeepChoices()
{
    MEVideoListEntry* entry = &m_list[m_entryIndex];
    MEVideoListDevice* mode = &entry->m_devices[m_deviceIndex];
    MEVideoListDepth* depth = &mode->m_depths[m_depthIndex];
    MEVideoListItem* item = &depth->m_items[m_modeIndex];

    m_config.m_api = entry->m_api;
    m_config.m_windowed = mode->m_canBeWindowed && IsChecked(0x3f2);
    if (m_config.m_windowed) {
        m_config.m_width = 640;
        m_config.m_height = 480;
    } else {
        m_config.m_width = item->m_width;
        m_config.m_height = item->m_height;
    }
    m_config.m_bitDepth = depth->m_bits;
    m_config.m_device = mode->m_device;
    m_config.m_glLibrary = mode->m_glLibrary;
}

// Sorts the depth entries by their bit count: bubble passes forward and back,
// each only as far as the last swap of the pass before. The big dialog
// function at 0x0049afc0 calls it.
// FUNCTION: GRACHTEN 0x0049ee70
void SortVideoDepths(MEVideoListDepth* p_first, MEVideoListDepth* p_last)
{
    if (p_last - p_first <= 1) {
        return;
    }
    MEVideoListDepth* last = p_last - 1;
    MEVideoListDepth* high = p_last - 1;
    while (p_first < high) {
        MEVideoListDepth* swap = NULL;
        MEVideoListDepth* it;
        for (it = p_first; it < high; it++) {
            if (it[1].m_bits < it[0].m_bits) {
                std::swap(it[0], it[1]);
                swap = it;
            }
        }
        high = swap;
        swap = last;
        for (it = high; it > p_first; it--) {
            if (it[0].m_bits < it[-1].m_bits) {
                std::swap(it[-1], it[0]);
                swap = it;
            }
        }
        p_first = swap;
    }
}
