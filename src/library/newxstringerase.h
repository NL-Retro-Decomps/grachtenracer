/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef NEWXSTRINGERASE_H
#define NEWXSTRINGERASE_H

#include "library/newxstring.h"

namespace std {
// The game's newer <xstring> freezes the string in erase, where VC6 SP4's
// header splits it before working out the count.
template<>
inline basic_string<char, char_traits<char>, allocator<char> >& basic_string<char, char_traits<char>, allocator<char> >::erase(
    size_type _P0, size_type _M
)
{
    if (_Len < _P0) {
        _Xran();
    }
    if (_Len - _P0 < _M) {
        _M = _Len - _P0;
    }
    if (0 < _M) {
        _Freeze();
        _Tr::move(_Ptr + _P0, _Ptr + _P0 + _M, _Len - _P0 - _M);
        size_type _N = _Len - _M;
        if (_Grow(_N)) {
            _Eos(_N);
        }
    }
    return (*this);
}
}

#endif
