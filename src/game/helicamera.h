#ifndef HELICAMERA_H
#define HELICAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed5d4
class CHeliCamera : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x00442480
    // CHeliCamera::`scalar deleting destructor'
    virtual ~CHeliCamera();
    CString GetName(); // vtable+0x24
};

#endif // HELICAMERA_H
