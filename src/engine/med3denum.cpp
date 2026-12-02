#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first

#include "decomp.h"

// The device enumeration of the DirectX 7 SDK samples (d3denum.cpp), changed
// to load DDRAW.DLL itself. The error codes are the sample's D3DENUMERR_*
// values. All names guessed.

#define D3DENUMERR_NODIRECTDRAW 0x81000004

// DDRAW.H of Visual C++ 6.0 only declares DirectDrawEnumerateEx's callback
// when WINVER is 0x0500 or later.
typedef BOOL(WINAPI* DDEnumCallbackExFunc)(GUID*, LPSTR, LPSTR, LPVOID, void*);
typedef HRESULT(WINAPI* DirectDrawEnumerateExFunc)(DDEnumCallbackExFunc, LPVOID, DWORD);
typedef HRESULT(WINAPI* DirectDrawCreateExFunc)(GUID*, LPVOID*, REFIID, IUnknown*);

// GLOBAL: GRACHTEN 0x00523eec
DirectDrawCreateExFunc g_directDrawCreateEx;

BOOL WINAPI DriverEnumCallback(GUID* p_guid, LPSTR p_description, LPSTR p_name, LPVOID p_context, void* p_monitor);

// Picks the first device that fits; 0x81000003 when none does.
// STUB: GRACHTEN 0x004a1f40
HRESULT SelectDefaultDevice()
{
    // TODO
    return S_OK;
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

// The DDRAW.DLL handle, kept by EnumerateDevices; the exe reads it from
// other files through this out-of-line getter. name guessed
// GLOBAL: GRACHTEN 0x00523ef4
HMODULE g_ddrawLibrary;

// FUNCTION: GRACHTEN 0x004a24b0
HMODULE GetDDrawLibrary() // name guessed
{
    return g_ddrawLibrary;
}
