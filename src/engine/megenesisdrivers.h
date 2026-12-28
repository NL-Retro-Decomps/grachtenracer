/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEGENESISDRIVERS_H
#define MEGENESISDRIVERS_H

#include <afx.h>
#include <list>

#include "decomp.h"
#include "engine/me3dapi.h"

// The callbacks the driver's enumerators call for each sub-driver and each
// mode; nonzero goes on. Genesis3D's DRV_ENUM_DRV_CB and DRV_ENUM_MODES_CB.
// names guessed
typedef BOOL MEGenesisEnumDriversCallback(int p_driver, char* p_name, void* p_context);
typedef BOOL MEGenesisEnumModesCallback(int p_mode, char* p_name, int p_width, int p_height, void* p_context);

// The first 0x24 bytes of MEGenesisDriver (me3dapi.h), the function table a
// driver DLL hands out. They are written out here instead of there because a
// name added to me3dapi.h moves code in the track and championship menus
// (docs/COMPILER.md). names guessed
struct MEGenesisDriverHead { // SIZE 0x24
    char* m_appName;       // 0x00
    int m_versionMajor;    // 0x04, 100
    int m_versionMinor;    // 0x08, 3
    int m_lastError;       // 0x0c
    char* m_lastErrorText; // 0x10
    // 0x14 and 0x18 list the sub-drivers and the modes of one.
    BOOL(__fastcall* m_enumSubDrivers)(MEGenesisEnumDriversCallback* p_callback, void* p_context);
    BOOL(__fastcall* m_enumModes)(int p_driver, char* p_name, MEGenesisEnumModesCallback* p_callback, void* p_context);
    undefined m_unk0x1c[0x08]; // 0x1c
};

// One screen mode of a Genesis sub-driver. names guessed
struct MEGenesisMode { // SIZE 0x10
    int m_id;       // 0x00
    CString m_name; // 0x04
    int m_width;    // 0x08
    int m_height;   // 0x0c
};

// SYNTHETIC: GRACHTEN 0x004b1870
// MEGenesisMode::~MEGenesisMode

// SYNTHETIC: GRACHTEN 0x004b1850
// MEGenesisMode::`scalar deleting destructor'

// One sub-driver of a Genesis driver DLL, with its modes. names guessed
struct MEGenesisDriverInfo { // SIZE 0x18
    ~MEGenesisDriverInfo()
    {
        while (m_modes.begin() != m_modes.end()) {
            delete *m_modes.begin();
            m_modes.erase(m_modes.begin());
        }
    }

    int m_id;                            // 0x00
    CString m_name;                      // 0x04
    CString m_library;                   // 0x08, the DLL it came from
    std::list<MEGenesisMode*> m_modes;   // 0x0c
};

// The drivers list a Genesis driver list holds. This is a separate base so
// that the list's constructor is a call while the empty string stays inline.
// name guessed
struct MEGenesisDriverListBase { // SIZE 0x0c
    __forceinline MEGenesisDriverListBase() {}
    std::list<MEGenesisDriverInfo*> m_drivers; // 0x00
};

// The sub-drivers and modes of the Genesis software driver DLLs: the video
// dialog lists them, and MEGenesis picks its mode from them. names guessed
class MEGenesisDriverList : public MEGenesisDriverListBase { // SIZE 0x18
public:
    MEGenesisDriverList() {}
    ~MEGenesisDriverList();
    void Load(const char* p_library);

    CString m_library;                         // 0x0c, the DLL being read
    MEGenesisDriverHead* m_driver;             // 0x10, its function table
    MEGenesisDriverInfo* m_current;            // 0x14, the sub-driver being read
};

// The exe has one copy of erase for both lists. names guessed
// TEMPLATE: GRACHTEN 0x004b1880
// ?erase@?$list@PAUMEGenesisMode@@V?$allocator@PAUMEGenesisMode@@@std@@@std@@QAE?AViterator@12@V312@@Z

// The list's constructor, out of line in the video dialog (0x0049be40) and
// in MEGenesis's constructor (0x004a52a0).
// TEMPLATE: GRACHTEN 0x0049d850
// ??0?$list@PAUMEGenesisDriverInfo@@V?$allocator@PAUMEGenesisDriverInfo@@@std@@@std@@QAE@ABV?$allocator@PAUMEGenesisDriverInfo@@@1@@Z

#endif // MEGENESISDRIVERS_H
