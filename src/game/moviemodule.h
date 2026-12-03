#ifndef MOVIEMODULE_H
#define MOVIEMODULE_H

#include "module.h"
#include "engine/memovie.h"

// The class chain comes from the RTTI. Its own slots are not declared yet.
// VTABLE: GRACHTEN 0x004ed06c
// SIZE 0x54
class CMovieModule : public CModule {
public:
    CMovieModule(CString p_file); // p_file name guessed
    // FUNCTION: GRACHTEN 0x0042d880
    // CMovieModule::`scalar deleting destructor'
    virtual ~CMovieModule();
    void VTable0x0c(); // vtable+0x0c, starts the movie
    void VTable0x10(); // vtable+0x10
    int VTable0x14();  // vtable+0x14, returns 0x19 to end the movie

    CString m_file;  // 0x18, name guessed
    MEMovie m_movie; // 0x1c, name guessed
    bool m_unk0x50;  // 0x50
};

#endif // MOVIEMODULE_H
