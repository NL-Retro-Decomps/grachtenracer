#ifndef SECTOR_H
#define SECTOR_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed8c0
// SIZE 0x10c
class CSector : public MEContainerControl {
public:
    CSector();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0044e260
    // CSector::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0044e280
    // CSector::~CSector

    CString GetName(); // vtable+0x24

    CString m_name;                    // 0xb0, name guessed
    MEBoundingBox m_unk0xb4;           // 0xb4
    std::vector<undefined4> m_unk0xdc; // 0xdc, element type not known yet
    std::vector<undefined4> m_unk0xec; // 0xec, element type not known yet
    std::vector<undefined4> m_unk0xfc; // 0xfc, element type not known yet
};

#endif // SECTOR_H
