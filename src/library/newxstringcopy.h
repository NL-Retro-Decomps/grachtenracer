/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef NEWXSTRINGCOPY_H
#define NEWXSTRINGCOPY_H

#include <string>

// For the file that makes the out-of-line _Copy first in the link
// (engine/metextcontrol.cpp); include it before library/newxstring.h.
namespace std {
// The game's newer <xstring> copies the whole length in _Copy: its _Grow has
// already cut the length down. VC6 SP4's header cuts it here.
template<>
inline void basic_string<char, char_traits<char>, allocator<char> >::_Copy(size_type _N)
{
    size_type _Ns = _N | _MIN_SIZE;
    if (max_size() < _Ns) {
        _Ns = _N;
    }
    _E* _S;
    _TRY_BEGIN
    _S = allocator.allocate(_Ns + 2, (void*) 0);
    _CATCH_ALL
    _Ns = _N;
    _S = allocator.allocate(_Ns + 2, (void*) 0);
    _CATCH_END
    if (0 < _Len) {
        _Tr::copy(_S + 1, _Ptr, _Len);
    }
    size_type _Olen = _Len;
    _Tidy(true);
    _Ptr = _S + 1;
    _Refcnt(_Ptr) = 0;
    _Res = _Ns;
    _Eos(_Olen);
}
}

#endif
