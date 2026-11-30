#ifndef LEVEL_H
#define LEVEL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed7b0
class CLevel : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x004499f0
    // CLevel::`scalar deleting destructor'
    virtual ~CLevel();
    CString GetName();                 // vtable+0x24
    void VTable0x34(MEControlCallback p_callback); // vtable+0x34
    void VTable0x3c(undefined4 p_unk); // vtable+0x3c

    undefined4 m_unk0xa0;               // 0xa0
    std::vector<MEControl*> m_unk0xa4;  // 0xa4
};

#endif // LEVEL_H
