#ifndef MED3DENUM_H
#define MED3DENUM_H

#include "engine/me3dapi.h" // MEDDSurfaceDesc2, MED3DDeviceDesc7

// The driver list of med3denum.cpp, which the video dialog reads too.

// One display mode of a device, with its size as text. names guessed
struct DdModeData { // SIZE 0xa8
    MEDDSurfaceDesc2 m_desc; // 0x00
    char m_name[0x28];     // 0x7c, "640 x 480 x 16"
    DdModeData* m_next;    // 0xa4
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

void FreeDriverList();           // name guessed
HRESULT EnumerateDevices();
DdDriverData* GetFirstDriver();  // name guessed

#endif // MED3DENUM_H
