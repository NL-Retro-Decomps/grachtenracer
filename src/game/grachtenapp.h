#ifndef GRACHTENAPP_H
#define GRACHTENAPP_H

#include <afxwin.h>
#include <vector>

#include "decomp.h"
#include "engine/mereferencable.h"

// One entry of the array at CGrachtenApp+0xd4: two CStrings and a list of
// CStrings. The entry size (0x20) follows from the shifts in 0x00408570.
// name guessed
struct CAppEntry { // SIZE 0x20, name guessed
    CString m_unk0x00;           // 0x00, name guessed
    CString m_unk0x04;           // 0x04, name guessed
    unsigned long m_unk0x08;     // 0x08
    unsigned long m_unk0x0c;     // 0x0c
    std::vector<CString> m_list; // 0x10, name guessed
};

// The object at CGrachtenApp+0xe4. All that is known is that its destructor
// (0x0040b980) frees an array of pointers. name guessed
class CAppRecord { // SIZE 0x38, name guessed
public:
    ~CAppRecord(); // 0x0040b980, name guessed

    unsigned char m_unk0x00[0x38]; // 0x00, the real layout is unknown
};

// A reference-counted pointer that releases its object when it is destroyed.
// The shape comes from the member at CGrachtenApp+0x168 in 0x00404df0.
// name guessed
class CRefPtr { // SIZE 4, name guessed
public:
    ~CRefPtr()
    {
        if (m_ptr != NULL) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEReferencable* m_ptr; // 0x00, name guessed
};

// The game's MFC application. The class chain comes from the RTTI.
// The original class does not declare a destructor: 0x00404df0 does not
// store the vtable pointer, which VC6 only leaves out of implicit ones.
// VTABLE: GRACHTEN 0x004ec5b4
class CGrachtenApp : public CWinApp {
public:
    CGrachtenApp(); // 0x00404f30

    // Member names guessed; the layout comes from the destructor 0x00404df0
    // and from the entry array used by 0x00408570 and its callers.
    unsigned long m_unk0xc0[5];       // 0xc0, five dwords we do not know
    std::vector<CAppEntry> m_entries; // 0xd4, name guessed
    CAppRecord m_unk0xe4;             // 0xe4, name guessed
    CString m_unk0x11c;               // 0x11c, name guessed
    unsigned long m_unk0x120[0x5];    // 0x120, gap
    unsigned long m_unk0x134;         // 0x134, name guessed: the index FUN_00405cc0 looks up
    unsigned long m_unk0x138[0xc];    // 0x138, gap up to 0x168

    CAppEntry* FUN_00405cc0(); // 0x00405cc0, not decompiled yet, name guessed
    CRefPtr m_unk0x168;               // 0x168, name guessed
};

// SYNTHETIC: GRACHTEN 0x00405010
// CGrachtenApp::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x00404df0
// CGrachtenApp::~CGrachtenApp

// The element-destructor callback the vector<CString> cleanup in the
// destructor 0x00404df0 calls.
// SYNTHETIC: GRACHTEN 0x00408750
// std::allocator<CString>::destroy

// The single instance of the application object. name guessed
extern CGrachtenApp theApp; // name guessed

#endif // GRACHTENAPP_H
