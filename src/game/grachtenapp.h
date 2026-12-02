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
    // 0x0c..0x0e are copied byte by byte in the entry copy constructor
    // (0x0040a680), so they are bytes, not one dword. name guessed
    unsigned char m_unk0x0c;     // 0x0c, name guessed
    unsigned char m_unk0x0d;     // 0x0d, name guessed
    unsigned char m_unk0x0e;     // 0x0e, name guessed
    std::vector<CString> m_list; // 0x10, name guessed
};

// The implicit destructor of one entry; _Destroy and the CGrachtenApp
// destructor use it.
// SYNTHETIC: GRACHTEN 0x00405e50
// CAppEntry::~CAppEntry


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

struct CTrackList;

// The game's MFC application. The class chain comes from the RTTI.
// The original class does not declare a destructor: 0x00404df0 does not
// store the vtable pointer, which VC6 only leaves out of implicit ones.
// VTABLE: GRACHTEN 0x004ec5b4
class CGrachtenApp : public CWinApp {
public:
    CGrachtenApp(); // 0x00404f30

    // Member names guessed; the layout comes from the destructor 0x00404df0
    // and from the entry array used by 0x00408570 and its callers.
    // The menus choose their slot 0x1c value from it (2 to 5, and 6 to 9).
    // Meaning not known yet.
    int m_unk0xc0;                    // 0xc0
    CTrackList* m_unk0xc4;            // 0xc4, the track menu reads its tracks from it
    unsigned long m_unk0xc8[3];       // 0xc8, three dwords we do not know
    std::vector<CAppEntry> m_entries; // 0xd4, name guessed
    CAppRecord m_unk0xe4;             // 0xe4, name guessed
    CString m_unk0x11c;               // 0x11c, name guessed
    unsigned long m_unk0x120[0x5];    // 0x120, gap
    unsigned long m_unk0x134;         // 0x134, name guessed: the index FUN_00405cc0 looks up
    unsigned long m_unk0x138[0xc];    // 0x138, gap up to 0x168

    CAppEntry* FUN_00405cc0(); // 0x00405cc0, not decompiled yet, name guessed
    void FUN_00405d00(const char* p_name); // 0x00405d00; CNewProfileMenu passes the new name
    void DropWordList();       // not in the exe, name guessed
    bool HasJoystick();        // 0x00408260, name guessed
    CRefPtr m_unk0x168;               // 0x168, name guessed
};

// The std::vector<CString> destructor; ~vector<CAppEntry> and the entry
// cleanup use it.
// TEMPLATE: GRACHTEN 0x004084f0
// ??1?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAE@XZ

// The std::vector<CAppEntry> destructor of m_entries.
// TEMPLATE: GRACHTEN 0x00408530
// ??1?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAE@XZ

// m_entries.insert(_Where, _X); one entry, reallocation grown by size().
// TEMPLATE: GRACHTEN 0x00408590
// ?insert@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAEPAUCAppEntry@@PAU3@ABU3@@Z

// Destroys a range of entries; insert calls it when it reallocates.
// TEMPLATE: GRACHTEN 0x00408720
// std::vector<CAppEntry,std::allocator<CAppEntry> >::_Destroy

// m_entries.insert(_Where, _M, _X); several entries.
// TEMPLATE: GRACHTEN 0x00408760
// ?insert@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QAEXPAUCAppEntry@@IABU3@@Z

// m_entries.size(); the insert above calls it to grow the storage.
// TEMPLATE: GRACHTEN 0x00408570
// ?size@?$vector@UCAppEntry@@V?$allocator@UCAppEntry@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x0040a680
// ?_Construct@std@@YAXPAUCAppEntry@@ABU2@@Z

// Copy-constructs a range of entries; insert calls it.
// TEMPLATE: GRACHTEN 0x00408a60
// std::vector<CAppEntry,std::allocator<CAppEntry> >::_Ucopy

// Copy-constructs N copies of one entry; insert calls it.
// TEMPLATE: GRACHTEN 0x00408aa0
// std::vector<CAppEntry,std::allocator<CAppEntry> >::_Ufill

// Shared copies the insert above calls.
// TEMPLATE: GRACHTEN 0x0040a1b0
// ?fill@std@@YAXPAUCAppEntry@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0040a430
// ?copy_backward@std@@YAPAUCAppEntry@@PAU2@00@Z

// CAppEntry's implicit assignment operator, used by fill and insert.
// SYNTHETIC: GRACHTEN 0x0040a7b0
// CAppEntry::operator=

// std::vector<CString>::operator=, used by CAppEntry::operator=.
// TEMPLATE: GRACHTEN 0x0040ac10
// ??4?$vector@VCString@@V?$allocator@VCString@@@std@@@std@@QAEAAV01@ABV01@@Z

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
