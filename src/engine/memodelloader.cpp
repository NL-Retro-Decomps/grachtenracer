#include "engine/mecontrol.h"

#include <algorithm>

// The model loader (0x004ad040, not decompiled yet) sits in a file of its
// own between the material code and meutil.cpp. It calls the members of its
// list of record lists out of line; these unused functions keep them in the
// build until the loader is decompiled. The derived classes are only there so
// the protected members can be named. names guessed
typedef std::vector<MEModelLoadUnk0x18> MEModelLoadList; // name guessed

struct CModelLoadListHolder : MEModelLoadList {
    static void Keep(const MEModelLoadUnk0x18& p_record); // name guessed
};

struct CModelLoadListsHolder : std::vector<MEModelLoadList> {
    static void Keep(const MEModelLoadList& p_list); // name guessed
};

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x004ad040
bool MEModel::LoadME00(const CString& p_file)
{
    // TODO
    return false;
}
#pragma auto_inline(on)

#pragma inline_depth(0)
void CModelLoadListHolder::Keep(const MEModelLoadUnk0x18& p_record) // name guessed
{
    CModelLoadListHolder v;
    if (v.size() == 0) {
        v._Ufill(v.begin(), 1, p_record);
        v._Ucopy(v.begin(), v.end(), v.begin());
    }
}

void CModelLoadListsHolder::Keep(const MEModelLoadList& p_list) // name guessed
{
    CModelLoadListsHolder v;
    if (v.size() == 0) {
        v._Ufill(v.begin(), 1, p_list);
        v._Ucopy(v.begin(), v.end(), v.begin());
        std::copy(v.begin(), v.end(), v.begin());
        std::copy_backward(v.begin(), v.end(), v.end());
        v._Destroy(v.begin(), v.end());
    }
}
#pragma inline_depth()
