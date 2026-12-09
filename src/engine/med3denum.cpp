#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first
#include <d3d.h> // D3DENUMRET_*
#include <stdio.h>
#include <string.h>

#include "decomp.h"
#include "engine/me3dapi.h" // MEDDSurfaceDesc2; MEDebugPrint comes with it

// The device enumeration of the DirectX 7 SDK samples (d3denum.cpp), changed
// to load DDRAW.DLL itself. The error codes are the sample's D3DENUMERR_*
// values. All names guessed.

#define D3DENUMERR_NODIRECTDRAW 0x81000004
#define D3DENUMERR_NODEVICES 0x81000003

// DDRAW.H of Visual C++ 6.0 only declares DirectDrawEnumerateEx's callback
// when WINVER is 0x0500 or later.
typedef BOOL(WINAPI* DDEnumCallbackExFunc)(GUID*, LPSTR, LPSTR, LPVOID, void*);
typedef HRESULT(WINAPI* DirectDrawEnumerateExFunc)(DDEnumCallbackExFunc, LPVOID, DWORD);
typedef HRESULT(WINAPI* DirectDrawCreateExFunc)(GUID*, LPVOID*, REFIID, IUnknown*);

// One display mode of a device, with its size as text. names guessed
struct DdModeData { // SIZE 0xa8
    MEDDSurfaceDesc2 m_desc; // 0x00
    char m_name[0x28];     // 0x7c, "640 x 480 x 16"
    DdModeData* m_next;    // 0xa4
};

// D3DDEVICEDESC7 of DirectX 7; only the fields used here. names guessed
struct MED3DDeviceDesc7 { // SIZE 0xec
    DWORD dwDevCaps;              // 0x00
    undefined m_unk0x04[0x70];    // 0x04
    DWORD dwDeviceRenderBitDepth; // 0x74, the DDBD_* depths it can draw to
    undefined m_unk0x78[0x4c];    // 0x78
    GUID deviceGUID;              // 0xc4
    undefined m_unk0xd4[0x18];    // 0xd4
};

// One Direct3D device of a driver; only the fields this file's enumeration
// touches are named. names guessed
struct DdDeviceData { // SIZE 0x12c
    char m_name[40];                // 0x00
    MED3DDeviceDesc7 m_desc;        // 0x28
    unsigned int m_unk0x114;        // 0x114, name guessed: the flag SelectDefaultDevice looks devices up by
    unsigned int m_unk0x118;        // 0x118, name guessed: SelectDefaultDevice wants it set for hardware
    unsigned int m_unk0x11c;        // 0x11c, set by SelectDefaultDevice
    DdModeData* m_selectedMode;     // 0x120, name guessed: 640 x 480 x 16, or else the first mode
    DdModeData* m_firstMode;        // 0x124, name guessed
    DdDeviceData* m_next;           // 0x128, name guessed
};

// One DirectDraw driver and its devices; DriverEnumCallback builds the list.
// Only the fields this file's enumeration touches are named. names guessed
struct DdDriverData { // SIZE 0x36c, DriverEnumCallback allocates that much
    GUID m_guid;                    // 0x00
    GUID* m_pGUID;                  // 0x10, NULL for the primary display driver
    char m_description[40];         // 0x14
    char m_name[40];                // 0x3c
    DWORD m_driverCapsSize;         // 0x64, DDCAPS of DirectX 7: 0x17c bytes
    undefined m_unk0x68[4];         // 0x68
    unsigned int m_unk0x6c;         // 0x6c, name guessed: its 0x80000 bit says "hardware"
    undefined m_unk0x70[0x170];     // 0x70
    DWORD m_helCapsSize;            // 0x1e0, the emulation layer's DDCAPS
    undefined m_unk0x1e4[0x178];    // 0x1e4
    void* m_monitor;                // 0x35c
    DdDeviceData* m_selectedDevice; // 0x360, name guessed: set by SelectDefaultDevice
    DdDeviceData* m_firstDevice;    // 0x364, name guessed
    DdDriverData* m_next;           // 0x368, name guessed
};

// GLOBAL: GRACHTEN 0x00523eec
DirectDrawCreateExFunc g_directDrawCreateEx;

// The DirectDraw object of the driver being enumerated. name guessed
// GLOBAL: GRACHTEN 0x00523ef0
IMEDirectDraw7* g_pDD;

// IDirect3D7 of DirectX 7, which Visual C++ 6.0 does not have; only the slots
// used here. names guessed
struct IMEDirect3D7 : public IUnknown {
    virtual HRESULT __stdcall EnumDevices(void* p_callback, void* p_context) = 0; // vtable+0x0c
};

extern "C" const GUID IID_IDirectDraw7;
// GLOBAL: GRACHTEN 0x004ef590
extern "C" const GUID IID_IDirect3D7 = {0xf5049e77, 0x4861, 0x11d2, {0xa4, 0x07, 0x00, 0xa0, 0xc9, 0x06, 0x29, 0xa8}};

// GLOBAL: GRACHTEN 0x004ef5e0
extern "C" const GUID IID_IDirect3DRefDevice = {0x50936643, 0x13e9, 0x11d1, {0x89, 0xaa, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};
// GLOBAL: GRACHTEN 0x004ef5f0
extern "C" const GUID IID_IDirect3DNullDevice = {0x8767df22, 0xbacc, 0x11d1, {0x89, 0x69, 0x00, 0xa0, 0xc9, 0x06, 0x29, 0xa8}};

HRESULT WINAPI DeviceEnumCallback(LPSTR p_description, LPSTR p_name, MED3DDeviceDesc7* p_desc, void* p_context);
HRESULT WINAPI ModeEnumCallback(MEDDSurfaceDesc2* p_desc, LPVOID p_context);

BOOL WINAPI DriverEnumCallback(GUID* p_guid, LPSTR p_description, LPSTR p_name, LPVOID p_context, void* p_monitor);

// The driver list DriverEnumCallback builds, and the driver that fits best.
// names guessed
// GLOBAL: GRACHTEN 0x00523ef4
DdDriverData* g_firstDriver;
// GLOBAL: GRACHTEN 0x00523ef8
DdDriverData* g_selectedDriver;

// Frees the driver list DriverEnumCallback built: every mode of every device
// of every driver, then the devices, then the drivers. name guessed
// FUNCTION: GRACHTEN 0x004a1ec0
void FreeDriverList() // name guessed
{
    DdDriverData* pDriver = g_firstDriver; // name guessed
    while (pDriver != NULL) {
        g_firstDriver = pDriver->m_next;
        DdDeviceData* pDevice = pDriver->m_firstDevice; // name guessed
        while (pDevice != NULL) {
            pDriver->m_firstDevice = pDevice->m_next;
            DdModeData* pMode = pDevice->m_firstMode; // name guessed
            while (pMode != NULL) {
                pDevice->m_firstMode = pMode->m_next;
                delete pMode;
                pMode = pDevice->m_firstMode;
            }
            delete pDevice;
            pDevice = pDriver->m_firstDevice;
        }
        delete pDriver;
        pDriver = g_firstDriver;
    }
}

// Walks the driver list four times, first asking for a hardware driver with a
// hardware z-buffer device and then relaxing that; the first device that fits
// becomes the default. 0x81000003 when the list holds nothing. names guessed
// FUNCTION: GRACHTEN 0x004a1f40
HRESULT SelectDefaultDevice()
{
    DdDriverData* pFirstDriver = g_firstDriver; // name guessed
    for (WORD wFlag = 0; wFlag < 4; wFlag++) { // name guessed
        WORD wFlags = ~wFlag; // name guessed
        unsigned int hwZBuffer = wFlags & 0x0001; // name guessed
        unsigned int hardwareOnly = (wFlags >> 1) & 0x0001; // name guessed

        for (DdDriverData* pDriver = pFirstDriver; pDriver != NULL; pDriver = pDriver->m_next) {
            if (hardwareOnly != 0 && (pDriver->m_unk0x6c & 0x00080000) == 0) {
                continue;
            }
            for (DdDeviceData* pDevice = pDriver->m_firstDevice; pDevice != NULL; pDevice = pDevice->m_next) {
                if (hwZBuffer == pDevice->m_unk0x114 &&
                    (hardwareOnly == 0 || pDevice->m_unk0x118 != 0)) {
                    pDevice->m_unk0x11c = hardwareOnly;
                    g_selectedDriver = pDriver;
                    pDriver->m_selectedDevice = pDevice;
                    return S_OK;
                }
            }
        }
    }
    return D3DENUMERR_NODEVICES;
}

// FUNCTION: GRACHTEN 0x004a1fd0
HRESULT EnumerateDevices()
{
    HMODULE library = LoadLibrary("DDRAW.DLL");
    if (library == NULL) {
        return D3DENUMERR_NODIRECTDRAW;
    }

    g_directDrawCreateEx = (DirectDrawCreateExFunc) GetProcAddress(library, "DirectDrawCreateEx");
    if (g_directDrawCreateEx == NULL) {
        return D3DENUMERR_NODIRECTDRAW;
    }

    DirectDrawEnumerateExFunc enumerate = (DirectDrawEnumerateExFunc) GetProcAddress(library, "DirectDrawEnumerateExA");
    if (enumerate == NULL) {
        return D3DENUMERR_NODIRECTDRAW;
    }

    enumerate(DriverEnumCallback, NULL, DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_DETACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES);
    SelectDefaultDevice();
    FreeLibrary(library);
    return S_OK;
}

// Adds one DirectDraw driver and its Direct3D devices to the list. A driver
// without devices is dropped again.
// FUNCTION: GRACHTEN 0x004a2040
BOOL WINAPI DriverEnumCallback(GUID* p_guid, LPSTR p_description, LPSTR p_name, LPVOID p_context, void* p_monitor)
{
    MEDebugPrint("DIRECTX: Driver %s (%s)\n", p_name, p_description);

    DdDriverData* pDriver = new DdDriverData; // name guessed
    if (pDriver == NULL) {
        return FALSE;
    }
    ZeroMemory(pDriver, sizeof(DdDriverData));

    if (p_guid != NULL) {
        pDriver->m_guid = *p_guid;
        pDriver->m_pGUID = &pDriver->m_guid;
    }
    strncpy(pDriver->m_description, p_description, 39);
    strncpy(pDriver->m_name, p_name, 39);
    pDriver->m_monitor = p_monitor;

    if (FAILED(g_directDrawCreateEx(p_guid, (void**) &g_pDD, IID_IDirectDraw7, NULL))) {
        return TRUE;
    }

    pDriver->m_driverCapsSize = 0x17c;
    pDriver->m_helCapsSize = 0x17c;
    g_pDD->GetCaps((LPDDCAPS) &pDriver->m_driverCapsSize, (LPDDCAPS) &pDriver->m_helCapsSize);

    IMEDirect3D7* pD3D = NULL; // name guessed
    if (FAILED(g_pDD->QueryInterface(IID_IDirect3D7, (void**) &pD3D))) {
        g_pDD->Release();
        return TRUE;
    }
    pD3D->EnumDevices(DeviceEnumCallback, pDriver);
    pD3D->Release();
    g_pDD->Release();

    if (pDriver->m_firstDevice != NULL) {
        DdDriverData** ppLink = &g_firstDriver; // name guessed
        while (*ppLink != NULL) {
            ppLink = &(*ppLink)->m_next;
        }
        *ppLink = pDriver;
    }
    else {
        delete pDriver;
    }
    return TRUE;
}

// Adds one Direct3D device of the driver, with its display modes. The null
// and reference devices are left out, and so are software devices of a
// secondary driver. A device without modes is dropped again.
// FUNCTION: GRACHTEN 0x004a21b0
HRESULT WINAPI DeviceEnumCallback(LPSTR p_description, LPSTR p_name, MED3DDeviceDesc7* p_desc, void* p_context)
{
    DdDriverData* pDriver = (DdDriverData*) p_context; // name guessed
    MEDebugPrint("DIRECTX: Device %s (%s)\n", p_name, p_description);

    if (p_desc->deviceGUID == IID_IDirect3DNullDevice) {
        return D3DENUMRET_OK;
    }
    if (p_desc->deviceGUID == IID_IDirect3DRefDevice) {
        return D3DENUMRET_OK;
    }

    DWORD dwHardware = p_desc->dwDevCaps & 0x00080000; // name guessed: D3DDEVCAPS_HWRASTERIZATION
    if (pDriver->m_pGUID != NULL && dwHardware == 0) {
        return D3DENUMRET_OK;
    }

    DdDeviceData* pDevice = new DdDeviceData; // name guessed
    if (pDevice == NULL) {
        return D3DENUMRET_CANCEL;
    }
    ZeroMemory(pDevice, sizeof(DdDeviceData));
    strncpy(pDevice->m_name, p_name, 39);
    memcpy(&pDevice->m_desc, p_desc, sizeof(MED3DDeviceDesc7));
    pDevice->m_unk0x114 = dwHardware;
    pDriver->m_selectedDevice = pDevice;

    g_pDD->EnumDisplayModes(0, NULL, pDevice, (LPDDENUMMODESCALLBACK) ModeEnumCallback);

    MEDDSurfaceDesc2 ddsd; // name guessed
    ddsd.dwSize = sizeof(ddsd);
    g_pDD->GetDisplayMode((LPDDSURFACEDESC) &ddsd);

    if (pDriver->m_unk0x6c & 0x00080000) {
        for (DdModeData* pMode = pDevice->m_firstMode; pMode != NULL; pMode = pMode->m_next) { // name guessed
            if (pMode->m_desc.ddpfPixelFormat.dwRGBBitCount == ddsd.ddpfPixelFormat.dwRGBBitCount) {
                pDevice->m_unk0x118 = TRUE;
                if (pDriver->m_pGUID == NULL) {
                    pDevice->m_unk0x11c = TRUE;
                }
                break;
            }
        }
    }

    if (pDevice->m_firstMode != NULL) {
        DdDeviceData** ppLink = &pDriver->m_firstDevice; // name guessed
        while (*ppLink != NULL) {
            ppLink = &(*ppLink)->m_next;
        }
        *ppLink = pDevice;
    }
    else {
        delete pDevice;
    }
    return D3DENUMRET_OK;
}

// Adds one display mode to the device's list when the device can draw at its
// depth; 640 x 480 x 16 becomes the selected mode. names guessed
// FUNCTION: GRACHTEN 0x004a2360
HRESULT WINAPI ModeEnumCallback(MEDDSurfaceDesc2* p_desc, LPVOID p_context)
{
    DdDeviceData* pDevice = (DdDeviceData*) p_context; // name guessed
    if (p_desc == NULL || pDevice == NULL) {
        return DDENUMRET_CANCEL;
    }
    MEDebugPrint(
        "DIRECTX: Mode %dx%dx%d\n",
        p_desc->dwWidth,
        p_desc->dwHeight,
        p_desc->ddpfPixelFormat.dwRGBBitCount
    );
    DWORD dwBitDepth = p_desc->ddpfPixelFormat.dwRGBBitCount; // name guessed
    DWORD dwDeviceDepths = pDevice->m_desc.dwDeviceRenderBitDepth; // name guessed
    if (dwBitDepth == 32) {
        if (!(dwDeviceDepths & DDBD_32)) {
            return DDENUMRET_OK;
        }
    }
    else if (dwBitDepth == 24) {
        if (!(dwDeviceDepths & DDBD_24)) {
            return DDENUMRET_OK;
        }
    }
    else if (dwBitDepth == 16) {
        if (!(dwDeviceDepths & DDBD_16)) {
            return DDENUMRET_OK;
        }
    }
    else if (dwBitDepth == 8) {
        return DDENUMRET_OK;
    }

    DdModeData* pMode = new DdModeData; // name guessed
    if (pMode == NULL) {
        return DDENUMRET_CANCEL;
    }
    ZeroMemory(pMode, sizeof(DdModeData));
    memcpy(&pMode->m_desc, p_desc, sizeof(MEDDSurfaceDesc2));
    sprintf(pMode->m_name, "%ld x %ld x %ld", p_desc->dwWidth, p_desc->dwHeight, dwBitDepth);

    DdModeData** ppLink = &pDevice->m_firstMode; // name guessed
    while (*ppLink != NULL) {
        ppLink = &(*ppLink)->m_next;
    }
    *ppLink = pMode;

    if (p_desc->dwWidth == 640 && p_desc->dwHeight == 480 && p_desc->ddpfPixelFormat.dwRGBBitCount == 16) {
        pDevice->m_selectedMode = pMode;
    }
    if (pDevice->m_selectedMode == NULL) {
        pDevice->m_selectedMode = pMode;
    }
    return DDENUMRET_OK;
}

// The out-of-line getter of the driver list; it was called g_ddrawLibrary
// before, but EnumerateDevices never stores the DDRAW.DLL handle anywhere.
// name guessed
// FUNCTION: GRACHTEN 0x004a24b0
DdDriverData* GetFirstDriver() // name guessed
{
    return g_firstDriver;
}
