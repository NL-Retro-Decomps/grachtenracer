/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mea3daudio.h"

// The helpers of Aureal's A3D SDK (ia3dutil), compiled into the game. Their
// messages give the names of A3dCreate and its ppA3d; the rest are guessed.

typedef HRESULT(STDAPICALLTYPE* MEDllRegisterServer)();

inline HRESULT A3dInitialize()
{
    HRESULT result = CoInitialize(NULL);
    if (FAILED(result)) {
        OutputDebugString("IA3dUtil: Failed to initialize the COM libraries.\n");
        return result;
    }
    result = A3dRegister();
    if (FAILED(result)) {
        OutputDebugString("IA3dUtil: Failed to register the A3D libraries.\n");
        return result;
    }
    return result;
}

inline HRESULT A3dCreate(GUID* p_driver, IA3d5** ppA3d, IUnknown* p_outer, DWORD p_features)
{
    IA3d5* created = NULL;
    if (ppA3d == NULL) {
        OutputDebugString("IA3dUtil::A3dCreate() - ppA3d is NULL.\n");
        return E_POINTER;
    }
    *ppA3d = NULL;
    A3dInitialize();
    HRESULT result = CoCreateInstance(CLSID_A3dApi, p_outer, CLSCTX_INPROC_SERVER, IID_IA3d5, (void**) &created);
    if (FAILED(result) || created == NULL) {
        OutputDebugString("IA3dUtil::A3dCreate() - Failed to CoCreate() IA3d interface.\n");
        return result;
    }
    result = created->Init(p_driver, p_features, 0);
    if (FAILED(result)) {
        created->Release();
        return result;
    }
    *ppA3d = created;
    return S_OK;
}

// Registers a3d.dll and a3dapi.dll with COM.
// FUNCTION: GRACHTEN 0x004b18e0
HRESULT A3dRegister()
{
    HINSTANCE library = LoadLibrary("a3d.dll");
    if (library == NULL) {
        OutputDebugString("IA3dUtil: Failed to load the A3D.DLL for registration.\n");
        return E_FAIL;
    }
    MEDllRegisterServer registerServer = (MEDllRegisterServer) GetProcAddress(library, "DllRegisterServer");
    if (registerServer == NULL) {
        OutputDebugString("IA3dUtil: Failed to get the DllRegisterServer() procedure address from the A3D.DLL.\n");
        return E_FAIL;
    }
    if (FAILED(registerServer())) {
        OutputDebugString("IA3dUtil: Failed to Register the A3D.DLL library.\n");
        return E_FAIL;
    }
    FreeLibrary(library);

    library = LoadLibrary("a3dapi.dll");
    if (library == NULL) {
        OutputDebugString("IA3dUtil: Failed to load the A3DAPI.DLL for registration.\n");
        return E_FAIL;
    }
    registerServer = (MEDllRegisterServer) GetProcAddress(library, "DllRegisterServer");
    if (registerServer == NULL) {
        OutputDebugString("IA3dUtil: Failed to get the DllRegisterServer() procedure address from the A3DAPI.DLL.\n");
        return E_FAIL;
    }
    if (FAILED(registerServer())) {
        OutputDebugString("IA3dUtil: Failed to Register the A3DAPI.DLL library.\n");
        return E_FAIL;
    }
    FreeLibrary(library);
    return S_OK;
}

// The original tests the flags with `|` where `&` was meant, so any hardware
// with sources counts as A3D hardware.
// FUNCTION: GRACHTEN 0x004b19c0
int A3dDetectHardware()
{
    int hardware = 0;
    A3dInitialize();
    IA3d5* device = NULL;
    if (FAILED(A3dCreate(NULL, &device, NULL, 0x80))) {
        return 0;
    }

    MEA3DHardwareCaps caps;
    memset(&caps, 0, sizeof(caps));
    caps.m_size = sizeof(caps);
    if (SUCCEEDED(device->GetHardwareCaps(&caps)) && caps.m_max3DBuffers > 0) {
        if (caps.m_flags | 8) {
            hardware = 1;
        }
        else if (caps.m_flags | 0x20) {
            hardware = 2;
        }
    }
    device->Release();
    CoUninitialize();
    return hardware;
}
