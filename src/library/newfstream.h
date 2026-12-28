/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef NEWFSTREAM_H
#define NEWFSTREAM_H

// The long double num_get overload calls _Stold. The original linker folded
// _Stold with _Stof (0x004caaea); ours keeps them apart. Declare the CRT
// helpers first so the macro cannot rename their prototypes (0x004385b0).
#include <XLOCINFO.H>
#define _Stold _Stof
#include <fstream>
#undef _Stold

namespace std {
// The game's newer <fstream> hands a file's own buffer to the stream buffer
// whenever there is a file; VC6 SP4's header skips that for files the buffer
// opened itself (_Closef). For the file that makes the out-of-line filebuf
// members first in the link (game/gameinfoparams.cpp).
template<>
inline void basic_filebuf<char, char_traits<char> >::_Init(_Filet* _Fp, _Initfl _Which)
{
    static _Tr::state_type _Stinit;
    _Closef = _Which == _Openfl;
    if (_Which == _Newfl) {
        _Loc.locale::~locale();
        new (&_Loc) locale;
        _Str = 0;
    }
    _Mysb::_Init();
    if (_Fp != 0 && sizeof(_E) == 1) {
        _Mysb::_Init(
            (_E**) &_Fp->_base, (_E**) &_Fp->_ptr, &_Fp->_cnt, (_E**) &_Fp->_base, (_E**) &_Fp->_ptr, &_Fp->_cnt
        );
    }
    _File = _Fp;
    _State = _Stinit;
    _State0 = _Stinit;
    _Pcvt = 0;
}
}

#endif
