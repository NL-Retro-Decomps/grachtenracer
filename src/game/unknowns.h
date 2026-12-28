/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// Small game functions whose original class is not known yet. The shapes
// below only say what the code does, not what it was called. Every name
// here is a guess.

#ifndef UNKNOWNS_H
#define UNKNOWNS_H

#include "decomp.h"
#include "engine/mereferencable.h"
#include "engine/methreedwords.h" // CThreeDwords lives here now
#include <ostream> // std::basic_ios, for CIos below
#include <vector>

#include "engine/mespline.h" // CEntryBuffer, MESpline

class MEAudioSource; // forward declaration only, the class lives in engine/audio/meaudio.h

// Holds a pointer to a reference counted object at 0x00. name guessed
class CRefHolder { // SIZE 0x04, name guessed
public:
    // AddRef() on the object behind m_ptr, if there is one.
    void AddRefHolder(); // 0x00403f20, name guessed

    // Takes one reference on p_ptr and drops the reference on the old object.
    // 0x00441410, name guessed
    CRefHolder* SetRef(MEReferencable* p_ptr);

    // Drops the reference on the object behind m_ptr and, when bit 0 of
    // p_flag is set, deletes this too. 0x0044d850, name guessed
    CRefHolder* ClearRef(int p_flag);

    MEReferencable* m_ptr; // 0x00
};

// The unidentified array's entries are four trivially copied dwords.
// Names and record fields guessed.
struct CEntryArrayEntry { // SIZE 0x10, name guessed
    unsigned long m_unk0x00; // 0x00, name guessed
    unsigned long m_unk0x04; // 0x04, name guessed
    unsigned long m_unk0x08; // 0x08, name guessed
    unsigned long m_unk0x0c; // 0x0c, name guessed
};

typedef std::vector<CEntryArrayEntry> CEntryArrayStorage; // name guessed

// The allocator and three pointers occupy 0x10 bytes. Name guessed.
class CEntryArray : public CEntryArrayStorage { // SIZE 0x10, name guessed
public:
    CEntryArrayEntry* GetFirstEntry(); // 0x0042bc30, name guessed
    CEntryArrayEntry* GetLastEntry(); // 0x0042bc40, name guessed
    CEntryArrayEntry* Erase(CEntryArrayEntry* p_entry); // 0x0042bc60, name guessed
};

// The std::numpunct<char> layout, only the fields the two 4-byte virtuals
// read. The class is a VC6 std:: template and is not decompiled; only the
// two 4-byte virtual methods are. names guessed
class CNumpunct { // SIZE 0x18, name guessed
public:
    char do_decimal_point() const;  // 0x00439da0, name guessed
    char do_thousands_sep() const;  // 0x00439db0, name guessed

    void* m_vptr;         // 0x00
    unsigned long m_Refs; // 0x04, the facet ref count
    unsigned char* m_Gr;  // 0x08, the grouping string
    char m_Dp;            // 0x0c, decimal point
    char m_Ks;            // 0x0d, thousands separator
    unsigned char* m_Nf;  // 0x10, false name
    unsigned char* m_Nt;  // 0x14, true name
};

// The std::basic_streambuf<char, std::char_traits<char>> layout, only the
// small virtuals that are decompiled. The class is a VC6 std:: template and
// is not decompiled; only its tiny virtual methods are. names guessed
class CStreambuf {
public:
    int overflow(int p_c);                  // 0x00408d50, name guessed
    int underflow() const;                  // 0x00408d60, name guessed
    CStreambuf* setbuf(char* p_buf, int p_n); // 0x00408f20, name guessed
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
    virtual int DestructorSlot() = 0; // placeholder, vtable+0x00
    virtual int overflow(int p_c) = 0; // placeholder, vtable+0x04, the callee xsputn calls with the character
    virtual int pbackfail() = 0; // placeholder, vtable+0x08
    virtual int showmanyc() = 0; // placeholder, vtable+0x0c
    virtual int underflow() = 0; // placeholder, vtable+0x10, the callee uflow calls
    virtual int uflow();          // 0x00408d70, name guessed
    virtual int xsgetn(char* p_s, int p_n); // 0x00408da0, name guessed
    virtual int xsputn(const char* p_s, int p_n); // 0x00408e40, name guessed

    unsigned long m_Gfirst;  // 0x04
    unsigned long m_Pfirst;  // 0x08
    unsigned long m_IGfirst; // 0x0c
    unsigned long m_IPfirst; // 0x10
    unsigned long m_Gnext;   // 0x14
    unsigned long m_Pnext;   // 0x18
    char** m_IGnext;         // 0x1c, the get pointer uflow moves
    char** m_IPnext;         // 0x20, the put pointer xsputn moves
    unsigned long m_Gcnt;    // 0x24
    unsigned long m_Pcnt;    // 0x28
    int* m_IGcnt;            // 0x2c, a count uflow steps back
    int* m_IPcnt;            // 0x30, a count xsputn steps back
};

#endif // UNKNOWNS_H
