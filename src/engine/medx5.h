#ifndef MEDX5_H
#define MEDX5_H

#include <afx.h>
#include <ddraw.h> // after afx.h, which MFC wants first

#include "decomp.h"

// The 3D API on DirectX 5. The class chain comes from the RTTI; the members
// of the base classes are not known yet, so they are padding here.

class ME3DAPI {
};

class ME3DSWAPI : public ME3DAPI {
};

// VTABLE: GRACHTEN 0x004ef0f4
class MEDX5 : public ME3DSWAPI {
public:
    virtual void ReleaseDC(HDC p_dc); // vtable+0x70, name guessed

    undefined m_unk0x04[0x480];      // 0x04
    LPDIRECTDRAWSURFACE m_surface;   // 0x484, name guessed. GetDC and ReleaseDC go to it; which surface it is (back buffer, primary) is not known yet
};

#endif // MEDX5_H
