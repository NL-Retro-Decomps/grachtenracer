/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/megenesisdrivers.h"

DECOMP_SIZE_ASSERT(MEGenesisDriverHead, 0x24)
DECOMP_SIZE_ASSERT(MEGenesisMode, 0x10)
DECOMP_SIZE_ASSERT(MEGenesisDriverInfo, 0x18)
DECOMP_SIZE_ASSERT(MEGenesisDriverList, 0x18)

int MEGetCPUInfo(int p_which); // mecpu.cpp

// The hook every Genesis driver DLL exports: it hands out the driver's
// function table. name guessed
typedef BOOL MEGenesisDriverHook(MEGenesisDriverHead** p_driver);

static BOOL EnumDrivers(int p_driver, char* p_name, void* p_context);
static BOOL EnumModes(int p_mode, char* p_name, int p_width, int p_height, void* p_context);

// Adds the sub-drivers of one driver DLL. The software drivers need MMX or
// 3DNow!. name guessed
// FUNCTION: GRACHTEN 0x004b1420
void MEGenesisDriverList::Load(const char* p_library)
{
    if (!MEGetCPUInfo(0x17) && !MEGetCPUInfo(0x1a)) {
        MEDebugPrint("GENESIS: No MMX or 3DNOW detected\n");
        return;
    }
    HMODULE library = LoadLibrary(p_library);
    if (library == NULL) {
        return;
    }
    MEGenesisDriverHook* hook = (MEGenesisDriverHook*) GetProcAddress(library, "DriverHook");
    if (hook != NULL) {
        MEGenesisDriverHead* driver;
        if (hook(&driver) && (driver->m_versionMajor == 100 || driver->m_versionMinor == 3)) {
            m_library = p_library;
            m_driver = driver;
            driver->m_enumSubDrivers(EnumDrivers, this);
        }
    }
    FreeLibrary(library);
}

// FUNCTION: GRACHTEN 0x004b14c0
static BOOL EnumDrivers(int p_driver, char* p_name, void* p_context)
{
    MEGenesisDriverList* list = (MEGenesisDriverList*) p_context;
    MEGenesisDriverHead* driver = list->m_driver;
    MEGenesisDriverInfo* info = new MEGenesisDriverInfo;
    info->m_id = p_driver;
    info->m_name = p_name;
    info->m_library = list->m_library;
    list->m_current = info;
    if (!driver->m_enumModes(p_driver, p_name, EnumModes, list)) {
        delete info;
        return FALSE;
    }
    list->m_drivers.push_back(info);
    return TRUE;
}

// FUNCTION: GRACHTEN 0x004b1670
static BOOL EnumModes(int p_mode, char* p_name, int p_width, int p_height, void* p_context)
{
    MEGenesisDriverInfo* info = ((MEGenesisDriverList*) p_context)->m_current;
    MEGenesisMode* mode = new MEGenesisMode;
    mode->m_id = p_mode;
    mode->m_name = p_name;
    mode->m_width = p_width;
    mode->m_height = p_height;
    info->m_modes.push_back(mode);
    return TRUE;
}

// FUNCTION: GRACHTEN 0x004b1700
MEGenesisDriverList::~MEGenesisDriverList()
{
    while (m_drivers.begin() != m_drivers.end()) {
        delete *m_drivers.begin();
        m_drivers.erase(m_drivers.begin());
    }
}
