#include <afxwin.h>
#include <objbase.h>

#include "engine/medialog.h"
#include "engine/med3denum.h"
#include "engine/megenesisdrivers.h"
#include "game/module.h" // g_unk0x520028, the empty text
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

// Control IDs of the dialog. names guessed
static const int IDOK_VIDEO = 0x3f3;
static const int IDCANCEL_VIDEO = 0x3f4;

// The order of the items of one list; the dialog sorts them with it.
// names guessed
// FUNCTION: GRACHTEN 0x0049a550
bool MEVideoListItem::operator<(const MEVideoListItem& p_other) const // name guessed
{
    if (m_width == p_other.m_width) {
        return m_height < p_other.m_height;
    }
    return m_width < p_other.m_width;
}

// Whether two items of a list are the same mode. name guessed
// FUNCTION: GRACHTEN 0x0049a580
bool MEVideoListItem::operator==(const MEVideoListItem& p_other) const // name guessed
{
    return m_width == p_other.m_width && m_height == p_other.m_height;
}

// The name of one bit depth, as the dialog's list of depths shows it. name guessed
// FUNCTION: GRACHTEN 0x0049a5b0
MEVideoListUnk0x18::MEVideoListUnk0x18(int p_bits) // name guessed
    : m_bits(p_bits)
{
    switch (p_bits) {
    case 8:
        m_unk0x00 = g_stringTable.GetString(113);
        break;
    case 15:
        m_unk0x00 = g_stringTable.GetString(114);
        break;
    case 16:
        m_unk0x00 = g_stringTable.GetString(115);
        break;
    case 24:
        m_unk0x00 = g_stringTable.GetString(116);
        break;
    case 32:
        m_unk0x00 = g_stringTable.GetString(117);
        break;
    default:
        m_unk0x00.Format(g_stringTable.GetString(118), p_bits);
    }
}

// FUNCTION: GRACHTEN 0x0049a6b0
int MEVideoListUnk0x18::FindItem(int p_width, int p_height)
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
MEVideoListUnk0x2c::MEVideoListUnk0x2c(const char* p_name, bool p_unk0x04, const GUID& p_device, const char* p_unk0x18)
    : m_unk0x00(p_name), m_unk0x04(p_unk0x04), m_device(p_device), m_unk0x18(p_unk0x18)
{
}

// FUNCTION: GRACHTEN 0x0049a7f0
MEVideoListEntry::MEVideoListEntry(int p_id, const char* p_name) : m_unk0x00(p_name), m_unk0x04(p_id)
{
}

// Collects the devices and modes the bits of p_apis ask for, drops the
// lists that came out empty, and builds the controls. names guessed
// 100%: the Boolean condition and block scopes give VC6 the original inline
// budget and stack slots, including the third FillNames' vector cleanup.
// FUNCTION: GRACHTEN 0x0049a820
MEVideoDialog::MEVideoDialog(HWND p_parent, int p_apis)
    : MEDialog(p_parent, 300, 330, g_stringTable.GetString(100)), m_unk0x50(0), m_unk0x54(0), m_unk0x58(0), m_unk0x5c(0)
{
    CWaitCursor wait; // name guessed
    if ((p_apis & 1) && MED3D::IsDirectDraw7Available()) {
        AddDirect3DEntry();
    }
    if (p_apis & 2) {
        AddOpenGLEntry();
    }
    if (p_apis & 4) {
        FUN_0049be40();
    }
    if (p_apis & 8) {
        AddSoftwareEntry();
    }

    for (unsigned int i = 0; i < m_list.size(); i++) {
        std::vector<MEVideoListUnk0x2c>& devices = m_list[i].m_unk0x08; // name guessed
        for (unsigned int j = 0; j < devices.size(); j++) {
            std::vector<MEVideoListUnk0x18>& depths = devices[j].m_unk0x1c; // name guessed
            for (unsigned int k = 0; k < depths.size(); k++) {
                bool cond2 = depths[k].m_items.size() == 0; // name guessed
                if (cond2) {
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
            {
                i--;
            }
        }
    }

    CreateLabel(0x3e8, 15, 15, 270, 18, false, g_stringTable.GetString(101));
    CreateComboBox(0x3e9, 15, 33, 270, 100);
    FillNames(0x3e9, m_list);
    CreateLabel(0x3ea, 15, 63, 270, 18, false, g_stringTable.GetString(102));
    {
        CreateComboBox(0x3eb, 15, 81, 270, 100);
    }
    FillNames(0x3eb, m_list[0].m_unk0x08);
    CreateLabel(0x3ed, 15, 111, 270, 18, false, g_stringTable.GetString(103));
    CreateComboBox(0x3ee, 15, 129, 270, 100);
    FillNames(0x3ee, m_list[0].m_unk0x08[0].m_unk0x1c);
    CreateLabel(0x3ef, 15, 159, 270, 18, false, g_stringTable.GetString(104));
    CreateSlider(0x3f0, 15, 177, 270, 30);
    CreateLabel(0x3f1, 15, 207, 270, 18, true, "x");
    if (p_apis & 0x10) {
        CreateCheckBox(0x3f2, 15, 240, 270, 18, g_stringTable.GetString(105));
    }
    {
        CreateButton(0x3f3, 15, 273, 80, 20, g_stringTable.GetString(0));
    }
    CreateButton(0x3f4, 205, 273, 80, 20, g_stringTable.GetString(1));
}

// FUNCTION: GRACHTEN 0x0049aee0
MEVideoDialog::~MEVideoDialog()
{
}

void SortVideoDepths(MEVideoListUnk0x18* p_first, MEVideoListUnk0x18* p_last); // below, name guessed

// Sorts the sizes of one depth the way SortVideoDepths sorts the depths.
// name guessed
inline void SortVideoItems(MEVideoListItem* p_first, MEVideoListItem* p_last)
{
    if (p_last - p_first <= 1) {
        return;
    }
    MEVideoListItem* first = p_first;   // name guessed
    MEVideoListItem* last = p_last - 1; // name guessed
    MEVideoListItem* high = p_last - 1; // name guessed
    while (first < high) {
        MEVideoListItem* swap = NULL; // name guessed
        MEVideoListItem* it;          // name guessed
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
// device's check box is set when one of them is hardware. names guessed
// FUNCTION: GRACHTEN 0x0049afc0
void MEVideoDialog::AddDirect3DEntry()
{
    MEVideoListEntry entry(0, g_stringTable.GetString(0x6a)); // name guessed
    EnumerateDevices();
    for (DdDriverData* driver = GetFirstDriver(); driver; driver = driver->m_next) { // name guessed
        const GUID* guid = driver->m_pGUID ? driver->m_pGUID : &GUID_NULL; // name guessed
        MEVideoListUnk0x2c device(driver->m_description, false, *guid, g_unk0x520028); // name guessed
        std::map<int, std::vector<MEVideoListItem> > modes; // name guessed
        for (DdDeviceData* d3d = driver->m_firstDevice; d3d; d3d = d3d->m_next) { // name guessed
            if (!d3d->m_unk0x114) {
                continue;
            }
            if (d3d->m_unk0x118) {
                device.m_unk0x04 = true;
            }
            for (DdModeData* mode = d3d->m_firstMode; mode; mode = mode->m_next) { // name guessed
                std::vector<MEVideoListItem>& items = modes[mode->m_desc.ddpfPixelFormat.dwRGBBitCount]; // name guessed
                MEVideoListItem item(mode->m_desc.dwWidth, mode->m_desc.dwHeight); // name guessed
                if (std::find(items.begin(), items.end(), item) == items.end()) {
                    items.push_back(item);
                }
            }
        }
        for (std::map<int, std::vector<MEVideoListItem> >::iterator it = modes.begin(); it != modes.end(); ++it) { // name guessed
            MEVideoListUnk0x18 depth((*it).first); // name guessed
            depth.m_items = (*it).second;
            SortVideoItems(depth.m_items.begin(), depth.m_items.end());
            device.m_unk0x1c.push_back(depth);
        }
        SortVideoDepths(device.m_unk0x1c.begin(), device.m_unk0x1c.end());
        entry.m_unk0x08.push_back(device);
    }
    FreeDriverList();
    m_list.push_back(entry);
}

// Adds entry 2 to the list: the system's OpenGL (opengl32.dll) in 16 and
// 32 bits and the 3dfx one (3dfxogl.dll) in 16 bits, each from 320 by 240
// to 1280 by 1024. names guessed
// FUNCTION: GRACHTEN 0x0049b860
void MEVideoDialog::AddOpenGLEntry()
{
    std::vector<MEVideoListItem> items; // name guessed
    items.push_back(MEVideoListItem(320, 240));
    items.push_back(MEVideoListItem(640, 480));
    items.push_back(MEVideoListItem(800, 600));
    items.push_back(MEVideoListItem(1024, 768));
    items.push_back(MEVideoListItem(1280, 1024));
    std::vector<MEVideoListUnk0x18> depths; // name guessed
    depths.push_back(MEVideoListUnk0x18(16));
    depths.back().m_items = items;
    depths.push_back(MEVideoListUnk0x18(32));
    depths.back().m_items = items;
    std::vector<MEVideoListUnk0x2c> devices; // name guessed
    devices.push_back(MEVideoListUnk0x2c(g_stringTable.GetString(0x6f), true, GUID_NULL, "opengl32.dll"));
    devices.back().m_unk0x1c = depths;
    devices.push_back(MEVideoListUnk0x2c(g_stringTable.GetString(0x70), false, GUID_NULL, "3dfxogl.dll"));
    depths.pop_back();
    devices.back().m_unk0x1c = depths;
    MEVideoListEntry entry(2, g_stringTable.GetString(0x6b)); // name guessed
    entry.m_unk0x08 = devices;
    m_list.push_back(entry);
}

// Bit 4 of the constructor's p_apis: entry 3, the Genesis software drivers,
// with every screen size their sub-drivers offer in 16 bits. A mode of -1 by
// -1 means the driver can draw in a window; then 320 by 240 stands in when
// there is no other size. names guessed
// FUNCTION: GRACHTEN 0x0049be40
void MEVideoDialog::FUN_0049be40()
{
    bool windowed = false; // name guessed
    MEGenesisDriverList drivers; // name guessed
    drivers.Load("SoftDrv2.dll");
    drivers.Load("SoftDrv.dll");
    std::vector<MEVideoListItem> items; // name guessed
    for (std::list<MEGenesisDriverInfo*>::iterator driver = drivers.m_drivers.begin(); driver != drivers.m_drivers.end(); driver++) {
        for (std::list<MEGenesisMode*>::iterator it = (*driver)->m_modes.begin(); it != (*driver)->m_modes.end(); it++) {
            if ((*it)->m_width == -1 && (*it)->m_height == -1) {
                windowed = true;
            } else {
                MEVideoListItem item((*it)->m_width, (*it)->m_height); // name guessed
                if (std::find(items.begin(), items.end(), item) == items.end()) {
                    items.push_back(item);
                }
            }
        }
    }
    if (items.empty() && windowed) {
        items.push_back(MEVideoListItem(320, 240));
    }
    std::vector<MEVideoListUnk0x18> depths; // name guessed
    depths.push_back(MEVideoListUnk0x18(16));
    depths.back().m_items = items;
    std::vector<MEVideoListUnk0x2c> devices; // name guessed
    devices.push_back(MEVideoListUnk0x2c(g_stringTable.GetString(0x6e), windowed, GUID_NULL, g_unk0x520028));
    devices.back().m_unk0x1c = depths;
    MEVideoListEntry entry(3, g_stringTable.GetString(0x6c)); // name guessed
    entry.m_unk0x08 = devices;
    m_list.push_back(entry);
}

// Prefer the requested bit depth, then 16, then the first entry. Names guessed.
static inline int FindDepth(const MEVideoListUnk0x2c* p_mode, int p_bits)
{
    unsigned int i;
    for (i = 0; i < p_mode->m_unk0x1c.size(); i++) {
        if (p_mode->m_unk0x1c[i].m_bits == p_bits) {
            return i;
        }
    }
    for (i = 0; i < p_mode->m_unk0x1c.size(); i++) {
        if (p_mode->m_unk0x1c[i].m_bits == 16) {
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
// constructor calls it. names guessed
// FUNCTION: GRACHTEN 0x0049c380
void MEVideoDialog::AddSoftwareEntry()
{
    std::vector<MEVideoListItem> items; // name guessed
    items.push_back(MEVideoListItem(320, 240));
    items.push_back(MEVideoListItem(640, 480));
    items.push_back(MEVideoListItem(800, 600));
    std::vector<MEVideoListUnk0x18> depths; // name guessed
    depths.push_back(MEVideoListUnk0x18(16));
    depths.back().m_items = items;
    std::vector<MEVideoListUnk0x2c> devices; // name guessed
    devices.push_back(MEVideoListUnk0x2c(g_stringTable.GetString(0x6e), true, GUID_NULL, g_unk0x520028));
    devices.back().m_unk0x1c = depths;
    MEVideoListEntry entry(4, g_stringTable.GetString(0x6d)); // name guessed
    entry.m_unk0x08 = devices;
    m_list.push_back(entry);
}

// A list changed: fills the lists below it, keeping the depth and the screen
// size of the old choice where it can (else 16 bits and 640 by 480), and
// moves the slider. names guessed
// FUNCTION: GRACHTEN 0x0049c7f0
void MEVideoDialog::VTable0x08(int p_id)
{
    MEVideoListEntry* entry = &m_list[m_unk0x50];            // name guessed
    MEVideoListUnk0x2c* mode = &entry->m_unk0x08[m_unk0x54]; // name guessed
    MEVideoListUnk0x18* depth = &mode->m_unk0x1c[m_unk0x58]; // name guessed
    MEVideoListItem* item = &depth->m_items[m_unk0x5c];      // name guessed

    switch (p_id) {
    case 0x3e9:
        m_unk0x50 = GetComboSelection(0x3e9);
        entry = &m_list[m_unk0x50];
        FillNames(0x3eb, entry->m_unk0x08);
        // fall through
    case 0x3eb: {
        m_unk0x54 = GetComboSelection(0x3eb);
        mode = &entry->m_unk0x08[m_unk0x54];
        FillNames(0x3ee, mode->m_unk0x1c);
        SetComboSelection(0x3ee, FindDepth(mode, depth->m_bits));
        EnableItem(0x3f2, mode->m_unk0x04);
        VTable0x0c(0x3f2);
    }
        // fall through
    case 0x3ee:
        m_unk0x58 = GetComboSelection(0x3ee);
        depth = &mode->m_unk0x1c[m_unk0x58];
        SetupSlider(0x3f0, 0, depth->m_items.size() - 1, 1);
        SetSliderPos(0x3f0, depth->FindItem(item->m_width, item->m_height));
        VTable0x10(0x3f0);
        break;
    }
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

// Restore each combo selection before filling the one below it. The wait
// cursor ends before the dialog's message loop starts. Local names guessed.
// FUNCTION: GRACHTEN 0x0049cae0
int MEVideoDialog::Run()
{
    {
        CWaitCursor wait;
        SetComboSelection(0x3e9, 0);
        unsigned int i;
        for (i = 0; i < m_list.size(); i++) {
            if (m_list[i].m_unk0x04 == m_config.m_api) {
                SetComboSelection(0x3e9, i);
                break;
            }
        }
        VTable0x08(0x3e9);

        MEVideoListEntry* entry = &m_list[GetComboSelection(0x3e9)];
        SetComboSelection(0x3eb, 0);
        for (i = 0; i < entry->m_unk0x08.size(); i++) {
            if (entry->m_unk0x08[i].m_device == m_config.m_device &&
                entry->m_unk0x08[i].m_unk0x18 == m_config.m_glLibrary) {
                SetComboSelection(0x3eb, i);
                break;
            }
        }
        VTable0x08(0x3eb);

        MEVideoListUnk0x2c* mode = &entry->m_unk0x08[GetComboSelection(0x3eb)];
        SetComboSelection(0x3ee, FindDepth(mode, m_config.m_bitDepth));
        VTable0x08(0x3ee);

        MEVideoListUnk0x18* depth = &mode->m_unk0x1c[GetComboSelection(0x3ee)];
        SetSliderPos(0x3f0, depth->FindItem(m_config.m_width, m_config.m_height));
        VTable0x10(0x3f0);
        SetCheck(0x3f2, m_config.m_unk0x10);
        VTable0x0c(0x3f2);
    }
    return MEDialog::Run();
}

// Copies the mode the sliders point at into the dialog's display config; the
// check box 0x3f2 asks for the standard 640 by 480 mode. names guessed
// FUNCTION: GRACHTEN 0x0049cd90
void MEVideoDialog::FUN_0049cd90()
{
    MEVideoListEntry* entry = &m_list[m_unk0x50];            // name guessed
    MEVideoListUnk0x2c* mode = &entry->m_unk0x08[m_unk0x54]; // name guessed
    MEVideoListUnk0x18* depth = &mode->m_unk0x1c[m_unk0x58]; // name guessed
    MEVideoListItem* item = &depth->m_items[m_unk0x5c];      // name guessed

    m_config.m_api = entry->m_unk0x04;
    m_config.m_unk0x10 = mode->m_unk0x04 && IsChecked(0x3f2);  // name guessed
    if (m_config.m_unk0x10) {
        m_config.m_width = 640;
        m_config.m_height = 480;
    } else {
        m_config.m_width = item->m_width;
        m_config.m_height = item->m_height;
    }
    m_config.m_bitDepth = depth->m_bits;
    m_config.m_device = mode->m_device;                      // name guessed
    m_config.m_glLibrary = mode->m_unk0x18;
}

// Sorts the depth entries by their bit count: bubble passes forward and back,
// each only as far as the last swap of the pass before. The big dialog
// function at 0x0049afc0 calls it. names guessed
// FUNCTION: GRACHTEN 0x0049ee70
void SortVideoDepths(MEVideoListUnk0x18* p_first, MEVideoListUnk0x18* p_last) // name guessed
{
    if (p_last - p_first <= 1) {
        return;
    }
    MEVideoListUnk0x18* last = p_last - 1; // name guessed
    MEVideoListUnk0x18* high = p_last - 1; // name guessed
    while (p_first < high) {
        MEVideoListUnk0x18* swap = NULL; // name guessed
        MEVideoListUnk0x18* it;          // name guessed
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

// The holder below is not in the exe, names guessed. The exe keeps the
// device entries' size out of line at 0x0049e040, called by the insert at
// 0x0049de40 and a list builder that is not decompiled yet. Keep turns the
// inline depth off for one statement, which keeps the call as a call and
// makes VC6 emit the member; the derived class is only there so the
// protected _Destroy can be named. Delete it once the caller is decompiled.
struct CVideoDeviceVectorHolder : std::vector<MEVideoListUnk0x2c> {
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CVideoDeviceVectorHolder::Keep() // name guessed
{
    CVideoDeviceVectorHolder v;
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
    }
}
#pragma inline_depth()

// The list builders also add to these lists one element at a time, copy,
// erase from and free them; the exe keeps those inserts, the assignments, an
// erase, two destructors and the members they call out of line (0x0049ce90
// to 0x004a07f0).
// names guessed
#pragma inline_depth(0)
void FUN_video_list_holder(MEVideoDialog* p_dialog, const MEVideoListEntry& p_entry, const MEVideoListUnk0x2c& p_device,
                           const MEVideoListUnk0x18& p_mode, const MEVideoListItem& p_item) // name guessed
{
    MEVideoListEntry& entry = p_dialog->m_list[0];            // name guessed
    MEVideoListUnk0x2c& device = entry.m_unk0x08[0];          // name guessed
    p_dialog->m_list.insert(p_dialog->m_list.end(), p_entry);
    entry.m_unk0x08.insert(entry.m_unk0x08.end(), p_device);
    device.m_unk0x1c.insert(device.m_unk0x1c.end(), p_mode);
    device.m_unk0x1c[0].m_items.insert(device.m_unk0x1c[0].m_items.end(), p_item);
    entry.m_unk0x08 = p_entry.m_unk0x08;
    device.m_unk0x1c = p_device.m_unk0x1c;
    device.m_unk0x1c[0].m_items = p_mode.m_items;
    device.m_unk0x1c.erase(device.m_unk0x1c.begin());
    entry.m_unk0x08.~vector();
    device.m_unk0x1c.~vector();
    std::swap(device.m_unk0x1c[0].m_items[0], device.m_unk0x1c[0].m_items[1]);
}
#pragma inline_depth()

// The compiler's assignment of one entry (0x004a0aa0), which the list builder
// at 0x0049a820 (not decompiled yet) calls. Called through a member pointer so
// VC6 generates it at the normal inline depth, with the device list's
// operator= inlined as in the exe (docs/COMPILER.md). Delete it with the
// holders above. names guessed
static MEVideoListEntry& (MEVideoListEntry::*g_assignEntry)(const MEVideoListEntry&) = &MEVideoListEntry::operator=;

void FUN_video_entry_assign_holder(MEVideoListEntry& p_to, const MEVideoListEntry& p_from) // name guessed
{
    (p_to.*g_assignEntry)(p_from);
}

