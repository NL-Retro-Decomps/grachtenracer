#ifndef BRIDGEBOUNDS_H
#define BRIDGEBOUNDS_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed200
class CBridgeBounds : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x00433a70
    // CBridgeBounds::`scalar deleting destructor'
    virtual ~CBridgeBounds();
    CString GetName(); // vtable+0x24
};

#endif // BRIDGEBOUNDS_H
