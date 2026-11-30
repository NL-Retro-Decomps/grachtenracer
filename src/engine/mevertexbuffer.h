#ifndef MEVERTEXBUFFER_H
#define MEVERTEXBUFFER_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

class MEVertexBuffer : public MEReferencable {
};

// VTABLE: GRACHTEN 0x004eeb14
class MEDefVertexBuffer : public MEVertexBuffer {
public:
    virtual void VTable0x0c(undefined4 p_unk); // vtable+0x0c

    undefined m_unk0x04[0x0c]; // 0x04
    undefined4 m_unk0x10;      // 0x10
};

#endif // MEVERTEXBUFFER_H
