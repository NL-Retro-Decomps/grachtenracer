#ifndef BOATCAMERA_H
#define BOATCAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ecec0
class CBoatCamera : public MECameraControl {
public:
    CString GetName(); // vtable+0x24
};

#endif // BOATCAMERA_H
