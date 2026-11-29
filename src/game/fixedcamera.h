#ifndef FIXEDCAMERA_H
#define FIXEDCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed50c
class CFixedCamera : public MECameraControl {
public:
    CString GetName(); // vtable+0x24
};

#endif // FIXEDCAMERA_H
