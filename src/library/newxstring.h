/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef NEWXSTRING_H
#define NEWXSTRING_H

#include <string>

namespace std {
// The game's newer <xstring> sets the length first in _Grow: 0 when it trims,
// else at most the new size. VC6 SP4's header leaves it. A shared string that
// becomes empty goes through _Tidy(true), which drops the count itself: where
// _Grow is inlined that stays a call (numpunct's do_grouping, 0x00439dc0).
template<>
inline bool basic_string<char, char_traits<char>, allocator<char> >::_Grow(size_type _N, bool _Trim)
{
    if (max_size() < _N) {
        _Xlen();
    }
    if (_Trim) {
        _Len = 0;
    }
    else if (_N < _Len) {
        _Len = _N;
    }
    if (_Ptr != 0 && _Refcnt(_Ptr) != 0 && _Refcnt(_Ptr) != _FROZEN) {
        if (_N == 0) {
            _Tidy(true);
            return (false);
        }
        else {
            _Copy(_N);
            return (true);
        }
    }
    if (_N == 0) {
        if (_Trim) {
            _Tidy(true);
        }
        else if (_Ptr != 0) {
            _Eos(0);
        }
        return (false);
    }
    else {
        if (_Trim && (_MIN_SIZE < _Res || _Res < _N)) {
            _Tidy(true);
            _Copy(_N);
        }
        else if (!_Trim && _Res < _N) {
            _Copy(_N);
        }
        return (true);
    }
}
}

#endif
