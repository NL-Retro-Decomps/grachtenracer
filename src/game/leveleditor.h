#ifndef LEVELEDITOR_H
#define LEVELEDITOR_H

#include "module.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CLevelEditor : public CModule {
public:
    CLevelEditor(); // not decompiled yet
    // The destructor is the compiler's. It reaches 98.6%: the original passes
    // MERefPtr::Clear (0x0041b700) to the array cleanup, because its linker
    // folded the identical ~MERefPtr into it. Ours keeps both.
    // FUNCTION: GRACHTEN 0x00424040
    // CLevelEditor::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00424060
    // CLevelEditor::~CLevelEditor

    bool VTable0x08(); // vtable+0x08, asks whether to quit
    void Suspend(); // name guessed: before a message box
    void Resume();  // name guessed: after it

    undefined m_unk0x18[0x04]; // 0x18
    int m_unk0x1c;             // 0x1c, 250 after a message box
    undefined m_unk0x20[0x18]; // 0x20
    // The constructor builds the first five from the exe's folder.
    CString m_unk0x38;                       // 0x38
    CString m_unk0x3c;                       // 0x3c
    CString m_unk0x40;                       // 0x40
    CString m_unk0x44;                       // 0x44
    CString m_unk0x48;                       // 0x48
    CString m_unk0x4c;                       // 0x4c
    MERefPtr<MEReferencable> m_unk0x50;      // 0x50
    undefined m_unk0x54[0x1c];               // 0x54
    MERefPtr<MEReferencable> m_unk0x70;      // 0x70
    MERefPtr<MEReferencable> m_unk0x74[6];   // 0x74
};

const char* GetEditorTitle(); // 0x0042b8d0, name guessed

#endif // LEVELEDITOR_H
