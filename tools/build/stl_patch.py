# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Make the game's version of VC6's <xtree> from the toolchain's own header.

The game's std::set and std::map are VC6 SP4's <xtree> with the change that
Dinkumware published for VC6 so that trees work across DLLs: the shared static
_Nil node (with its _Nilrefs count and _Lockit) becomes a member of each tree,
right after _Head, and each node gets an _Isnil byte after _Color. The
iterators and the static _Min/_Max test that byte; the other members still
compare against the _Nil member. _Min/_Max are defined outside the class as
the game calls _Min out of line, but VC6 inlines them anyway (an open
question, see docs/COMPILER.md). Evidence: 0x0044a270 (iterator increment,
out-of-line _Min at 0x0044b840), 0x00449c70
(a tree's _Init: _Nil = _Buynode(0, _Black), _Isnil = 1), 0x0045f840
(_Buynode clears _Isnil) and 0x0044b270 (insert compares against the _Nil
member). See docs/COMPILER.md.

The header is generated into build/include/, which the compiler searches
before the toolchain's include folder, so no Microsoft code is kept in the
repository. Every replacement must match exactly once, or the build stops.
"""
from pathlib import Path

# Bump when the edits change, so build.py throws away objects built with the old header.
VERSION = 1

MIN_MAX_INLINE = """        static _Nodeptr _Max(_Nodeptr _P)
                {while (_Right(_P) != _Nil)
                        _P = _Right(_P);
                return (_P); }
        static _Nodeptr _Min(_Nodeptr _P)
                {while (_Left(_P) != _Nil)
                        _P = _Left(_P);
                return (_P); }
"""

MIN_MAX_OUTSIDE = """template<class _K, class _Ty, class _Kfn, class _Pr, class _A>
        _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Nodeptr
                _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Max(_Nodeptr _P)
                {while (!_Isnil(_Right(_P)))
                        _P = _Right(_P);
                return (_P); }
template<class _K, class _Ty, class _Kfn, class _Pr, class _A>
        _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Nodeptr
                _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Min(_Nodeptr _P)
                {while (!_Isnil(_Left(_P)))
                        _P = _Left(_P);
                return (_P); }
"""

EDITS = [
    # The node: a char colour and the _Isnil byte.
    ("""                _Ty _Value;
                _Redbl _Color;
                };""",
     """                _Ty _Value;
                char _Color, _Isnil;
                };"""),
    ("        typedef _REFERENCE_X(_Redbl, _A) _Rbref;\n",
     "        typedef char& _Rbref;\n"),
    ("""        static _Keyref _Key(_Nodeptr _P)""",
     """        static char& _Isnil(_Nodeptr _P)
                {return ((char&)(*_P)._Isnil); }
        static _Keyref _Key(_Nodeptr _P)"""),
    # The iterators can no longer reach _Nil.
    ("                        else if (_Left(_Ptr) != _Nil)\n",
     "                        else if (!_Isnil(_Left(_Ptr)))\n"),
    ("                        {if (_Right(_Ptr) != _Nil)\n                                _Ptr = _Min(",
     "                        {if (!_Isnil(_Right(_Ptr)))\n                                _Ptr = _Min("),
    # The destructor frees the tree's own _Nil.
    ("""                _Head = 0, _Size = 0;
                _Nodeptr _Tmp = 0;
                        {_Lockit _Lk;
                        if (--_Nilrefs == 0)
                                {_Tmp = _Nil;
                                _Nil = 0; }}
                if (_Tmp != 0)
                        _Freenode(_Tmp); }""",
     """                _Head = 0, _Size = 0;
                _Freenode(_Nil);
                _Nil = 0; }"""),
    ("""                        {std::swap(_Head, _X._Head);
""",
     """                        {std::swap(_Head, _X._Head);
                        std::swap(_Nil, _X._Nil);
"""),
    ("""        static _Nodeptr _Nil;
        static size_t _Nilrefs;
""", ""),
    # _Init builds the tree's own _Nil.
    ("""                {_Nodeptr _Tmp = _Buynode(0, _Black);
                {_Lockit _Lk;
                if (_Nil == 0)
                                {_Nil = _Tmp;
                                _Tmp = 0;
                        _Left(_Nil) = 0, _Right(_Nil) = 0; }
                        ++_Nilrefs; }
                if (_Tmp != 0)
                        _Freenode(_Tmp);
                _Head = _Buynode(_Nil, _Red), _Size = 0;""",
     """                {_Nil = _Buynode(0, _Black);
                _Isnil(_Nil) = 1;
                _Left(_Nil) = 0, _Right(_Nil) = 0;
                _Head = _Buynode(_Nil, _Red), _Size = 0;"""),
    (MIN_MAX_INLINE,
     """        static _Nodeptr _Max(_Nodeptr _P);
        static _Nodeptr _Min(_Nodeptr _P);
"""),
    ("""        _Nodeptr _Buynode(_Nodeptr _Parg, _Redbl _Carg)
                {_Nodeptr _S = (_Nodeptr)allocator._Charalloc(
                        1 * sizeof (_Node));
                _Parent(_S) = _Parg;
                _Color(_S) = _Carg;
                return (_S); }""",
     """        _Nodeptr _Buynode(_Nodeptr _Parg, char _Carg)
                {_Nodeptr _S = (_Nodeptr)allocator._Charalloc(
                        1 * sizeof (_Node));
                _Parent(_S) = _Parg;
                _Color(_S) = _Carg;
                _Isnil(_S) = 0;
                return (_S); }"""),
    ("""        _Nodeptr _Head;
        bool _Multi;""",
     """        _Nodeptr _Head;
        _Nodeptr _Nil;
        bool _Multi;"""),
    ("""template<class _K, class _Ty, class _Kfn, class _Pr, class _A>
        _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Nodeptr
                _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Nil = 0;
template<class _K, class _Ty, class _Kfn, class _Pr, class _A>
        size_t _Tree<_K, _Ty, _Kfn, _Pr, _A>::_Nilrefs = 0;
""", MIN_MAX_OUTSIDE),
]


def make_xtree(src: Path, dst: Path):
    text = src.read_text(encoding='latin-1')
    for old, new in EDITS:
        if text.count(old) != 1:
            raise SystemExit(f'stl_patch: {src} does not look like VC6 SP4 <xtree> '
                             f'({text.count(old)} matches for {old.splitlines()[0].strip()!r})')
        text = text.replace(old, new)
    dst.write_text(text, encoding='latin-1')
