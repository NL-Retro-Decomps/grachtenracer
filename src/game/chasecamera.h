#ifndef CHASECAMERA_H
#define CHASECAMERA_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed394
class CChaseCamera : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x0043e580
    // CChaseCamera::`scalar deleting destructor'
    virtual ~CChaseCamera();
    CString GetName(); // vtable+0x24
};

#endif // CHASECAMERA_H
