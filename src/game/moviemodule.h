#ifndef MOVIEMODULE_H
#define MOVIEMODULE_H

#include "module.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CMovieModule : public CModule {
public:
    CMovieModule(undefined4 p_unk); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0042d880
    // CMovieModule::`scalar deleting destructor'
    virtual ~CMovieModule();
};

#endif // MOVIEMODULE_H
