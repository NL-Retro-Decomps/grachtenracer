// Small game functions whose original class is not known yet. The shapes
// below only say what the code does, not what it was called. Every name
// here is a guess.

#ifndef UNKNOWNS_H
#define UNKNOWNS_H

#include "decomp.h"
#include "engine/mereferencable.h"
#include "engine/methreedwords.h" // CThreeDwords lives here now
#include <ostream> // std::basic_ios, for CIos below

// Holds a pointer to a reference counted object at 0x00. name guessed
class CRefHolder { // SIZE 0x04, name guessed
public:
    // AddRef() on the object behind m_unk0x00, if there is one.
    void AddRefHolder(); // 0x00403f20, name guessed

    MEReferencable* m_unk0x00; // 0x00, name guessed
};

// Copy-outs the first dword behind the pointer at 0x04 into the argument.
// name guessed
class CPtrSource { // SIZE 0x08, name guessed
public:
    void GetPtr(void*& p_out); // 0x0040ae00, name guessed

    unsigned long m_unk0x00; // 0x00, placeholder: the real member is unknown
    void** m_unk0x04; // 0x04, name guessed
};

// A hand-written array of 0x20-sized entries, like std::vector but with
// out-of-line members: the first entry is at 0x04, the end of the entries
// at 0x08 and the end of the storage at 0x0c. Used by the high-score /
// profile code; the entries hold CStrings. name guessed
class CEntryArray { // SIZE 0x10, name guessed
public:
    unsigned char* GetFirstEntry(); // 0x0042bc30, name guessed
    unsigned char* GetLastEntry(); // 0x0042bc40, name guessed

    unsigned long m_unk0x00; // 0x00, placeholder: the real member is unknown
    unsigned char* m_unk0x04; // 0x04, first entry
    unsigned char* m_unk0x08; // 0x08, one past the last entry
    unsigned char* m_unk0x0c; // 0x0c, one past the storage
};

// The std::numpunct<char> layout, only the fields the two 4-byte virtuals
// read. The class is a VC6 std:: template and is not decompiled; only the
// two 4-byte virtual methods are. names guessed
class CNumpunct { // SIZE 0x18, name guessed
public:
    char do_decimal_point() const;  // 0x00439da0, name guessed
    char do_thousands_sep() const;  // 0x00439db0, name guessed

    void* m_vptr;         // 0x00
    unsigned long m_unk0x04; // 0x04, the facet ref count
    unsigned char* m_unk0x08; // 0x08, the grouping string
    char m_Dp;            // 0x0c, decimal point
    char m_Ks;            // 0x0d, thousands separator
    unsigned char* m_unk0x10; // 0x10, false name
    unsigned char* m_unk0x14; // 0x14, true name
};

// The std::streampos (std::fpos<int> in the exe) layout, only the part the
// two seek defaults of CStreambuf below build: the exe's out-of-line
// constructor (0x00409ad0, not decompiled yet) stores _BADOFF (-1) in the
// offset and zeroes the file position and the conversion state. names guessed
class CStreampos { // SIZE 0x18, name guessed
public:
    // The exe's streampos constructor, inlined into its callers; the call to
    // Init below stays out of line, as in the exe. name guessed
    CStreampos(int p_off) { Init(p_off); }
    void Init(int p_off); // 0x00409ad0, not decompiled yet, name guessed
    long m_Off;       // 0x00, name guessed: the offset, _BADOFF (-1) when bad
    __int64 m_Fpos;   // 0x08, name guessed: the file position, from std::_Fpz
    int m_State;      // 0x10, name guessed: the conversion state, from a zero
};

// The std::basic_streambuf<char, std::char_traits<char>> layout, only the
// small virtuals that are decompiled. The class is a VC6 std:: template and
// is not decompiled; only its tiny virtual methods are. names guessed
class CStreambuf {
public:
    int overflow(int p_c);                  // 0x00408d50, name guessed
    int underflow() const;                  // 0x00408d60, name guessed
    CStreambuf* setbuf(char* p_buf, int p_n); // 0x00408f20, name guessed
    CStreampos seekoff(long p_off, int p_dir, int p_mode); // 0x00408ee0, name guessed
    CStreampos seekpos(CStreampos p_pos, int p_mode); // 0x00408f00, name guessed
};

// The std::basic_streambuf<char, std::char_traits<char>> layout, kept only so
// the uflow virtual (vtable+0x14), the xsgetn virtual (vtable+0x18) and the
// xsputn virtual (vtable+0x1c) compile to the exe's bytes: uflow calls the
// virtual at vtable+0x10 and moves two buffer pointers; xsgetn copies from the
// get buffer and calls uflow; xsputn copies to the put buffer and calls the
// virtual at vtable+0x04. The five pure virtuals before uflow are placeholders
// that put those callees at their slots; the class is a VC6 std:: template and
// is not decompiled. names guessed
class CStreambufUflow { // name guessed
public:
    virtual int VTable0x00() = 0; // placeholder, vtable+0x00
    virtual int VTable0x04(int p_c) = 0; // placeholder, vtable+0x04, the callee xsputn calls with the character
    virtual int VTable0x08() = 0; // placeholder, vtable+0x08
    virtual int VTable0x0c() = 0; // placeholder, vtable+0x0c
    virtual int VTable0x10() = 0; // placeholder, vtable+0x10, the callee uflow calls
    virtual int uflow();          // 0x00408d70, name guessed
    virtual int xsgetn(char* p_s, int p_n); // 0x00408da0, name guessed
    virtual int xsputn(const char* p_s, int p_n); // 0x00408e40, name guessed

    unsigned long m_unk0x04; // 0x04
    unsigned long m_unk0x08; // 0x08
    unsigned long m_unk0x0c; // 0x0c
    unsigned long m_unk0x10; // 0x10
    unsigned long m_unk0x14; // 0x14
    unsigned long m_unk0x18; // 0x18
    char** m_unk0x1c;        // 0x1c, name guessed: the get pointer uflow moves
    char** m_unk0x20;        // 0x20, name guessed: the put pointer xsputn moves
    unsigned long m_unk0x24; // 0x24
    unsigned long m_unk0x28; // 0x28
    int* m_unk0x2c;          // 0x2c, name guessed: a count uflow steps back
    int* m_unk0x30;          // 0x30, name guessed: a count xsputn steps back
};

// The std::basic_ios<char> layout, only the destructor that is decompiled.
// The class is a VC6 std:: template and is not decompiled; the destructors
// of the exe's streams reach this one. name guessed
class CIos : public std::basic_ios<char, std::char_traits<char> > { // name guessed
public:
    ~CIos(); // 0x00409980, name guessed
};

// A streambuf-derived class of the game's file code. Its constructor
// (0x00435060) is not decompiled yet, so only the layout the one function
// below writes is here; the real object is larger (it stores a pointer at
// 0x50). names guessed
// SIZE 0x34 is only the part up to the last member written below
class CUnknownFilebuf { // SIZE 0x34, name guessed
public:
    void FUN_00435da0(void* p_1, void* p_2, void* p_3, void* p_4, void* p_5, void* p_6); // 0x00435da0, name guessed

    void* m_unk0x00; // 0x00, name guessed
    void* m_unk0x04; // 0x04, name guessed
    void* m_unk0x08; // 0x08, name guessed
    void* m_unk0x0c; // 0x0c, name guessed
    void* m_unk0x10; // 0x10, name guessed
    void* m_unk0x14; // 0x14, name guessed
    void* m_unk0x18; // 0x18, name guessed
    void* m_unk0x1c; // 0x1c, name guessed
    void* m_unk0x20; // 0x20, name guessed
    void* m_unk0x24; // 0x24, name guessed
    void* m_unk0x28; // 0x28, name guessed
    void* m_unk0x2c; // 0x2c, name guessed
    void* m_unk0x30; // 0x30, name guessed
};

// A block of six 4-byte values the AI path code copies around; the code
// around the copy reads the first two as pointers. Its class is not known.
// name guessed
class CUnknownPathBlock { // SIZE 0x18, name guessed
public:
    CUnknownPathBlock(const CUnknownPathBlock& p_other); // 0x0045b8b0, copy constructor, name guessed

    unsigned long m_unk0x00; // 0x00, name guessed
    unsigned long m_unk0x04; // 0x04, name guessed
    unsigned long m_unk0x08; // 0x08, name guessed
    unsigned long m_unk0x0c; // 0x0c, name guessed
    unsigned long m_unk0x10; // 0x10, name guessed
    unsigned long m_unk0x14; // 0x14, name guessed
};

// The base of the locale facets the exe carries: the RTTI of the vtable at
// 0x004ed294 calls it std::locale::facet. Only its destructor is claimed.
// It is the function the deleting destructors of the derived facets call
// before they free the object, and it only puts the vtable pointer back.
// names guessed
// VTABLE: GRACHTEN 0x004ed294
class CFacet {
public:
    // name guessed. The one slot of the original's vtable holds the class's
    // deleting destructor (0x0043aa80); that one is not claimed.
    virtual ~CFacet();
};

#endif // UNKNOWNS_H
