#ifndef LEVEL_H
#define LEVEL_H

#include <afx.h>

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed7b0
class CLevel : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x004499f0
    // CLevel::`scalar deleting destructor'
    virtual ~CLevel();
    CString GetName();                 // vtable+0x24
    bool VTable0x28(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, the sectors' pick nearest to p_from
    void VTable0x34(MEControlCallback p_callback); // vtable+0x34
    void VTable0x3c(undefined4 p_unk); // vtable+0x3c
    void FUN_0044a220(CString p_str); // 0x0044a220, name guessed
    int FindSector(const MEVector2& p_point); // name guessed: index of the child sector holding (x, 0, y), or -1
    void FUN_0044b070(undefined4 p_unk); // 0x0044b070, name guessed

    undefined m_unk0xa0[0x04];         // 0xa0, gap before the child list
    std::vector<MEControl*> m_unk0xa4; // 0xa8 in our build; the CString at
                                       // 0xb0 overlaps the vector's third
                                       // pointer, which nothing matched yet
                                       // reads. The original layout differs.
                                       // name guessed
};

#endif // LEVEL_H
