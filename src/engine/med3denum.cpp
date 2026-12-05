#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first
#include <stdio.h>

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

// One Direct3D device of a driver; only the fields this file's enumeration
// touches are named. names guessed
struct DdDeviceData { // SIZE 0x12c
    undefined m_unk0x00[0x9c];      // 0x00
    DWORD m_renderBitDepth;         // 0x9c, name guessed: the DDBD_* depths it can draw to
    undefined m_unk0xa0[0x74];      // 0xa0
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
    undefined m_unk0x00[0x6c];      // 0x00
    unsigned int m_unk0x6c;         // 0x6c, name guessed: its 0x80000 bit says "hardware"
    undefined m_unk0x70[0x2f0];     // 0x70
    DdDeviceData* m_selectedDevice; // 0x360, name guessed: set by SelectDefaultDevice
    DdDeviceData* m_firstDevice;    // 0x364, name guessed
    DdDriverData* m_next;           // 0x368, name guessed
};

// GLOBAL: GRACHTEN 0x00523eec
DirectDrawCreateExFunc g_directDrawCreateEx;

BOOL WINAPI DriverEnumCallback(GUID* p_guid, LPSTR p_description, LPSTR p_name, LPVOID p_context, void* p_monitor);

// The driver list DriverEnumCallback builds, and the driver that fits best.
// names guessed
// GLOBAL: GRACHTEN 0x00523ef4
DdDriverData* g_firstDriver;
// GLOBAL: GRACHTEN 0x00523ef8
DdDriverData* g_selectedDriver;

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

// Adds one DirectDraw driver and its Direct3D devices to the list.
// STUB: GRACHTEN 0x004a2040
BOOL WINAPI DriverEnumCallback(GUID* p_guid, LPSTR p_description, LPSTR p_name, LPVOID p_context, void* p_monitor)
{
    // TODO
    return TRUE;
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
    DWORD dwDeviceDepths = pDevice->m_renderBitDepth; // name guessed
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
