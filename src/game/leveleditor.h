#ifndef LEVELEDITOR_H
#define LEVELEDITOR_H

#include "module.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CLevelEditor : public CModule {
public:
    CLevelEditor(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00424040
    // CLevelEditor::`scalar deleting destructor'
    virtual ~CLevelEditor();

    void Suspend(); // name guessed: before a message box
    void Resume();  // name guessed: after it

    undefined m_unk0x18[0x04]; // 0x18
    int m_unk0x1c;             // 0x1c, 250 after a message box
};

#endif // LEVELEDITOR_H
