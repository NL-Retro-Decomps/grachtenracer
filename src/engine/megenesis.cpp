/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <string.h>

#include "engine/me3dapi.h"
#include "engine/megenesisdrivers.h"
#include "engine/mevertexbuffer.h"

// In engine/genesis.cpp.
void __fastcall geVec3d_Set(geVec3d* p_v, float p_x, float p_y, float p_z);
void __fastcall geXForm3d_SetIdentity(geXForm3d* p_m);

// The callback lets the driver point its lightmap data at the engine global. names guessed
void SetUpGenesisLightmap(void* p_data, void* p_unused);

// FUNCTION: GRACHTEN 0x004a52a0
MEGenesis::MEGenesis(HWND p_hwnd, int p_width, int p_height, bool p_windowed)
    : ME3DSWAPI(p_hwnd, p_width, p_height, p_windowed, 0x10),
      m_library(NULL), m_driver(NULL), m_flags(0), m_texture(0)
{
    int MEGetCPUInfo(int p_which); // name guessed
    // What the driver DLL's DriverHook exports. name guessed
    typedef BOOL MEGenesisDriverHook(MEGenesisDriver** p_driver);

    // The rest of the Genesis driver function table that only MEGenesis reads.
    // names guessed
    struct MEGenesisDriverMore {
        undefined m_unk0x00[0x20];              // 0x00
        BOOL(__fastcall* m_init)(void* p_hook); // 0x20
        undefined m_unk0x24[0x88];              // 0x24
        void (*m_setupLightmap)(void*, void*);  // 0xac
        void* m_globalInfo;                     // 0xb0
    };

    // What a Genesis driver's Init is handed: the sub-driver, mode and window
    // to use. names guessed
    struct MEGenesisDriverHookData { // SIZE 0x614
        char m_appName[0x200];    // 0x00
        int m_driver;             // 0x200
        char m_driverName[0x200]; // 0x204
        int m_mode;               // 0x404
        char m_modeName[0x200];   // 0x408
        int m_width;              // 0x608
        int m_height;             // 0x60c
        HWND m_hwnd;              // 0x610
    };

    m_ok = false;
    if (!MEGetCPUInfo(0x17) && !MEGetCPUInfo(0x1a)) {
        MEDebugPrint("GENESIS: No MMX or 3DNOW detected\n");
        return;
    }

    MEGenesisDriverList drivers; // name guessed
    drivers.Load("SoftDrv2.dll");
    drivers.Load("SoftDrv.dll");

    MEGenesisDriverInfo* driver = NULL; // name guessed
    MEGenesisMode* mode = NULL;         // name guessed
    std::list<MEGenesisDriverInfo*>::iterator it = drivers.m_drivers.begin(); // name guessed
    while (it != drivers.m_drivers.end() && driver == NULL) {
        for (std::list<MEGenesisMode*>::iterator modeIt = (*it)->m_modes.begin(); modeIt != (*it)->m_modes.end(); modeIt++) {
            if ((p_windowed && (*modeIt)->m_width == -1 && (*modeIt)->m_height == -1) ||
                ((*modeIt)->m_width == p_width && (*modeIt)->m_height == p_height)) {
                driver = *it;
                mode = *modeIt;
                break;
            }
        }
        it++;
    }
    if (driver == NULL) {
        if (drivers.m_drivers.empty()) {
            return;
        }
        driver = drivers.m_drivers.front();
    }
    if (mode == NULL) {
        if (driver->m_modes.empty()) {
            return;
        }
        mode = driver->m_modes.front();
    }

    m_library = LoadLibrary(driver->m_library);
    if (m_library == NULL) {
        return;
    }
    MEGenesisDriverHook* hook = (MEGenesisDriverHook*) GetProcAddress(m_library, "DriverHook");
    if (hook == NULL || !hook(&m_driver)) {
        return;
    }

    ((MEGenesisDriverMore*) m_driver)->m_setupLightmap = SetUpGenesisLightmap;
    ((MEGenesisDriverMore*) m_driver)->m_globalInfo = &m_state;

    MEGenesisDriverHookData data;
    data.m_driver = driver->m_id;
    strncpy(data.m_driverName, driver->m_name, sizeof(data.m_driverName));
    data.m_mode = mode->m_id;
    data.m_width = mode->m_width;
    data.m_height = mode->m_height;
    data.m_hwnd = p_hwnd;
    strncpy(data.m_modeName, mode->m_name, sizeof(data.m_modeName));
    data.m_driverName[sizeof(data.m_driverName) - 1] = '\0';
    data.m_modeName[sizeof(data.m_modeName) - 1] = '\0';
    if (!((MEGenesisDriverMore*) m_driver)->m_init(&data)) {
        return;
    }
    m_ok = true;
    Initialize();
}

// FUNCTION: GRACHTEN 0x004a5550
CString MEGenesis::GetName()
{
    return "Genesis";
}

// The engine global the driver lightmap setup points at. name guessed
// GLOBAL: GRACHTEN 0x00523fb0
char g_unk0x523fb0; // name guessed

// Points the driver lightmap data at the engine global. names guessed
// FUNCTION: GRACHTEN 0x004a5580
void SetUpGenesisLightmap(void* p_data, void* p_unused)
{
    *(void**) ((char*) p_data + 0x0c) = &g_unk0x523fb0;
    *(void**) ((char*) p_data + 0x10) = 0;
}

// FUNCTION: GRACHTEN 0x004a55c0
MEGenesis::~MEGenesis()
{
    Shutdown();
    if (m_driver) {
        m_driver->m_shutdown();
    }
    if (m_library) {
        FreeLibrary(m_library);
    }
    m_library = NULL;
    m_driver = NULL;
}

// FUNCTION: GRACHTEN 0x004a5650
void MEGenesis::Flip()
{
    m_driver->m_endScene();
}

// FUNCTION: GRACHTEN 0x004a5660
bool MEGenesis::BeginScene()
{
    ME3DAPI::BeginScene();
    memset(&m_state, 0, sizeof(m_state));
    geXForm3d_SetIdentity(&m_state.m_xform);
    geVec3d_Set(&m_state.m_unk0x60, 0.0f, 0.0f, 1.0f);
    m_state.m_unk0x6c = 0.0f;
    m_state.m_unk0x70 = 0.0f;
    m_state.m_unk0x74[0] = 1.0f;
    m_state.m_unk0x74[1] = 1.0f;
    m_state.m_unk0x74[2] = 1.0f;
    m_state.m_unk0x74[3] = 1.0f;
    m_state.m_unk0x74[4] = 1.0f;
    return m_driver->m_beginScene(1, 1, &m_viewport) != 0;
}

// FUNCTION: GRACHTEN 0x004a56f0
METexture* MEGenesis::CreateTexture()
{
    return new MEGenesisTexture(this);
}

// FUNCTION: GRACHTEN 0x004a5750
void MEGenesis::SetDepthMode(bool p_test, bool p_write)
{
    if (p_test) {
        m_flags &= ~4;
    }
    else {
        m_flags |= 4;
    }
    if (p_write) {
        m_flags &= ~8;
    }
    else {
        m_flags |= 8;
    }
}

// FUNCTION: GRACHTEN 0x004a5790
void MEGenesis::SetBlendMode(BOOL p_on)
{
    if (p_on) {
        m_flags |= 1;
    }
    else {
        m_flags &= ~1;
    }
}

// FUNCTION: GRACHTEN 0x004a57c0
void MEGenesis::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_texture = static_cast<MEGenesisTexture*>(p_texture)->m_handle;
    }
    else {
        m_texture = 0;
    }
}

// FUNCTION: GRACHTEN 0x004a57f0
void MEGenesis::DrawPolygon(MEPolygon* p_polygon)
{
    GE_TLVertex vertices[20]; // name guessed
    for (int i = 0; i < p_polygon->m_count; i++) {
        vertices[i].x = p_polygon->m_vertices[i].m_position.m_x;
        vertices[i].y = p_polygon->m_vertices[i].m_position.m_y;
        vertices[i].z = p_polygon->m_vertices[i].m_position.m_z;
        vertices[i].u = p_polygon->m_vertices[i].m_texCoord[0];
        vertices[i].v = p_polygon->m_vertices[i].m_texCoord[1];
        vertices[i].r = p_polygon->m_vertices[i].m_color.m_red;
        vertices[i].g = p_polygon->m_vertices[i].m_color.m_green;
        vertices[i].b = p_polygon->m_vertices[i].m_color.m_blue;
        vertices[i].a = 255.0f;
    }
    if (m_texture) {
        m_driver->m_renderTexturePoly(vertices, p_polygon->m_count, m_texture, m_flags);
    }
    else {
        m_driver->m_renderGouraudPoly(vertices, p_polygon->m_count, m_flags);
    }
}

// Empty in the exe.
void MEGenesis::Clear(const MEColor& p_color)
{
}

void MEGenesis::ClearViewport(const MEColor& p_color)
{
}

void MEGenesis::ClearDepth()
{
}

void MEGenesis::DrawLine(MEVertex* p_vertices)
{
}

// The exe folds this with MEOpenGL's.
HDC MEGenesis::GetDC()
{
    return m_targetDC ? m_targetDC : m_hdc;
}
// No alpha test, cull mode or fog in software: empty in the exe too.
void MEGenesis::SetAlphaTest(bool p_on, float p_ref)
{
}

void MEGenesis::SetCullMode(int p_mode)
{
}

void MEGenesis::ApplyFog(const MEFog& p_fog)
{
}
