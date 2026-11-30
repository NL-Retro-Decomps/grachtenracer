#ifndef DIRECTORCAMERA_H
#define DIRECTORCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed408
class CDirectorCamera : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x0043f4d0
    // CDirectorCamera::`scalar deleting destructor'
    virtual ~CDirectorCamera();
    CString GetName(); // vtable+0x24
};

#endif // DIRECTORCAMERA_H
