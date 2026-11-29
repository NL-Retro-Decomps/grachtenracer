#ifndef ME3DAPI_H
#define ME3DAPI_H

#include <afx.h>

#include "decomp.h"

// The 3D APIs the engine can draw with. The class chain comes from the RTTI:
// ME3DSWAPI sits between ME3DAPI and the ones that draw through a surface
// (GDI, Genesis, DirectX 5). Only the matched slots are declared.

class ME3DAPI {
public:
    virtual CString GetName() = 0; // vtable+0x04, name guessed
};

class ME3DSWAPI : public ME3DAPI {
};

// VTABLE: GRACHTEN 0x004eea5c
class MED3D : public ME3DAPI {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004eef10
class MEGDI : public ME3DSWAPI {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004eefb0
class MEGenesis : public ME3DSWAPI {
public:
    CString GetName(); // vtable+0x04
};

// VTABLE: GRACHTEN 0x004ef050
class MEOpenGL : public ME3DAPI {
public:
    CString GetName(); // vtable+0x04
};

#endif // ME3DAPI_H
