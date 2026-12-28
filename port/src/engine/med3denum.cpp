/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/med3denum.h"
#include "engine/me3dapi.h"

// The port's version of src/engine/med3denum.cpp, the list of Direct3D drivers.
// The settings only ask whether there is one that isn't software.

static DdDeviceData g_device;
static DdDriverData g_driver;

HRESULT EnumerateDevices()
{
    g_device.m_hardware = 1;
    g_driver.m_firstDevice = &g_device;
    g_driver.m_selectedDevice = &g_device;
    return DD_OK;
}

DdDriverData* GetFirstDriver()
{
    return g_driver.m_firstDevice ? &g_driver : NULL;
}

void FreeDriverList()
{
    g_driver.m_firstDevice = NULL;
}

// In the original it is in med3d.cpp. The game plays its videos only with
// DirectDraw 7. The port has its own way (game/moviemodule.cpp).
bool MED3D::IsDirectDraw7Available()
{
    return true;
}
