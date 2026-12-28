# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Try small rewrites of one function's source and keep those that bring it closer to the original.

Usage: python3 -I tools/permute.py ADDR [--minutes N] [--jobs N] [--seed N] [--symbol TEXT] [--score] [--slow]

ADDR is the address in a `// FUNCTION:` (or STUB, TEMPLATE, LIBRARY) annotation in src/.
The permuter changes only that function's body, with the rewrites that docs/COMPILER.md
keeps finding: the order of two statements, parentheses around a sub-expression, the
operand order of + * == != & | ^, a < b against b > a, a < b against !(a >= b), `x += y`
against `x = x + y`, x++ against ++x and x += 1, `if (c) {A} else {B}` against
`if (!(c)) {B} else {A}`, `if (a && b)` against two ifs, a condition in a `bool` first,
statements in their own { } block, and `int x = e;` against `int x; x = e;`. And from the
levers in docs/COMPILER.md: `c ? a : b` against `!c ? b : a`, against an if/else (or an early
return), and `c ? f(a) : f(b)` against `f(c ? a : b)`; an else after a `return` against none;
a local used once put back into its use, and a sub-expression of a float or integer local put
in a named local of its own; `T b = a;` against `T b = <a's value>;`; signed against unsigned
locals and casts; `!p` against `p == 0`, `if (p)` against `if (p != 0)`, `.empty()` against
`.size() == 0`; `it++` against `++it` in a for; `0.5f` against `0.5`; and a declaration without
a value moved to the top of its block or down to its first use; `v = a & b;` against `v = a; v &= b;`;
brackets round every argument of a call at once; a use of a local copy against the global or
member it was copied from; the limit of a for in a local that later loops share; and a statement
moved more than one place in its block.

Each candidate is compiled with the build's flags as part of its whole .cpp (so /Ob2 inlines
the same functions as in the build) and scored against the original: the number of instruction
lines that differ, with relocated operands masked and branches inside the function compared
by the number of instructions they jump. Calls are compared as "call <reloc>", so a wrong callee does not show here; check
the result with tools/reccmp.sh. The headers are most of a compile, so the file is preprocessed
once and each candidate compiled from that (about 8 times faster under Wine), when that gives
the original body the same code; a new best is confirmed in the whole file. --slow does not.

The search stacks a few rewrites per try, wanders among versions as good as the current one,
sometimes takes a step back (a change can take two steps), and when everything near the
current version has been tried, stacks more and starts again from one of the best found.
At the end, the changes in the best version that the score does not need are taken back one
by one (for at most a minute; --no-cleanup does not), and the result written as one more file.

A better candidate is written to build/permute/<addr>/ as the whole file plus a diff of the
body, and printed. Nothing in src/ changes. The rewrites keep the code valid C++, but not
always the same meaning (two statements that depend on each other can swap): read every
suggestion, keep only what a 2000 developer could have written, and confirm with
tools/check.sh. Zero differing lines means the normalized instruction sequences agree.
Check call targets, relocated data and behavior, then confirm the linked result with
tools/reccmp.sh and tools/check.sh.

Stops after --minutes (default 10), at 0 differing lines, or when no untried version is left.
--jobs sets the parallel compiles (default: the number of CPUs). --score only scores the source
as it is. --symbol picks the function in the object when its name is ambiguous (a substring of
the decorated name).
"""
import argparse, difflib, hashlib, math, os, random, re, shutil, signal, subprocess, sys, tempfile, time
import threading
from concurrent.futures import ThreadPoolExecutor, FIRST_COMPLETED, wait
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools' / 'analysis'))
sys.path.insert(0, str(ROOT / 'tools' / 'build'))
import capstone  # noqa: E402
from coff import COFF  # noqa: E402
from pe import PE  # noqa: E402
import build  # noqa: E402

SRC = ROOT / 'src'
ANNOTATION_RE = re.compile(r'//\s*(FUNCTION|STUB|TEMPLATE|LIBRARY|SYNTHETIC):\s*GRACHTEN\s+0x0*([0-9a-fA-F]+)')
PAD = (0x90, 0xcc)
# Sources are read and written byte for byte: some string literals are Windows-1252, not UTF-8.
ENCODING = 'latin-1'
IMAGE = (0x400000, 0x600000)

# ---------------------------------------------------------------------------------------------
# Finding the function


def find_function(addr):
    """(path, text, body_start, body_end, name, symbol): the body is text[body_start:body_end].

    symbol is the start of the decorated name (?Name@Class@, ??0Class@ for a constructor)."""
    hits = []
    for path in sorted(SRC.rglob('*.cpp')):
        text = path.read_text(encoding=ENCODING)
        for m in ANNOTATION_RE.finditer(text):
            if int(m.group(2), 16) == addr:
                hits.append((path, text, m.end()))
    if not hits:
        sys.exit(f'no annotation for 0x{addr:08x} in a .cpp under src/')
    if len(hits) > 1:
        sys.exit(f'0x{addr:08x} is annotated more than once: ' + ', '.join(str(h[0]) for h in hits))
    path, text, pos = hits[0]
    toks = tokenize(text[pos:])
    # The signature runs up to the first '{' outside parentheses; skip further annotation comments.
    depth, open_at = 0, None
    for kind, tok, off in toks:
        if kind in ('comment', 'ws', 'pp'):
            continue
        if tok == '(':
            depth += 1
        elif tok == ')':
            depth -= 1
        elif tok == ';' and depth == 0:
            sys.exit(f'0x{addr:08x}: the annotation is not followed by a function definition')
        elif tok == '{' and depth == 0:
            open_at = off
            break
    if open_at is None:
        sys.exit(f'0x{addr:08x}: no function body found')
    sig = re.sub(r'//[^\n]*|^\s*#[^\n]*', '', text[pos:pos + open_at], flags=re.M)
    m = re.search(r'(\w+)\s*::\s*(~?\w+)\s*\(', sig)
    if m:
        cls, meth = m.groups()
        name = f'{cls}::{meth}'
        symbol = f'??0{cls}@' if meth == cls else f'??1{cls}@' if meth.startswith('~') else f'?{meth}@{cls}@'
    else:
        m = re.search(r'(\w+)\s*\(', sig)
        name = m.group(1) if m else ''
        symbol = f'?{name}@'
    start = pos + open_at + 1
    depth = 1
    for kind, tok, off in tokenize(text[start:]):
        if kind in ('comment', 'string', 'ws', 'pp'):
            continue
        if tok == '{':
            depth += 1
        elif tok == '}':
            depth -= 1
            if depth == 0:
                return path, text, start, start + off, name, symbol
    sys.exit(f'0x{addr:08x}: unbalanced braces')


# ---------------------------------------------------------------------------------------------
# Tokens

TOKEN_RE = re.compile(r'''
    (?P<ws>\s+)
  | (?P<comment>//[^\n]*|/\*.*?\*/)
  | (?P<pp>\#[^\n]*)
  | (?P<string>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')
  | (?P<num>(?:0[xX][0-9a-fA-F]+|\d+\.?\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?)[uUlLfF]*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<op>->\*?|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|::|[-+*/%&|^!~<>=?:;,.(){}\[\]])
''', re.S | re.X)


def tokenize(text):
    """[(kind, text, offset)] for all of text, whitespace and comments included."""
    out, pos = [], 0
    while pos < len(text):
        m = TOKEN_RE.match(text, pos)
        if not m:
            out.append(('op', text[pos], pos))
            pos += 1
            continue
        out.append((m.lastgroup, m.group(), pos))
        pos = m.end()
    return out


PREC = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '<': 10, '>': 10, '<=': 10,
        '>=': 10, '==': 9, '!=': 9, '&': 8, '^': 7, '|': 6, '&&': 5, '||': 4, '?': 3, ':': 3}
ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}
COMMUTATIVE = {'+', '*', '==', '!=', '&', '|', '^'}
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<='}
KEYWORDS = {'if', 'else', 'for', 'while', 'do', 'switch', 'case', 'default', 'return', 'break',
            'continue', 'goto', 'sizeof', 'new', 'delete', 'throw', 'try', 'catch'}
TYPES = {'float', 'double', 'int', 'unsigned', 'signed', 'char', 'short', 'long', 'bool', 'const', 'void'}
UNARY = {'-', '+', '!', '~', '*', '&'}
CLOSE = {')': '(', ']': '['}
OPEN = {'(': ')', '[': ']'}


def merge_templates(text, items):
    """Join `Name<Args>` into one name token, so its <> are not read as comparisons.

    Only when everything between the brackets looks like a type list."""
    out, i = [], 0
    while i < len(items):
        kind, tok, off = items[i]
        if kind == 'id':
            j, depth, ok = i + 1, 0, False
            while j < len(items) and items[j][0] in ('ws', 'comment'):
                j += 1
            if j < len(items) and items[j][1] == '<':
                for x in range(j, len(items)):
                    k2, t2, _ = items[x]
                    if t2 == '<':
                        depth += 1
                    elif t2 == '>':
                        depth -= 1
                        if depth == 0:
                            ok = True
                            break
                    elif t2 == '>>':
                        depth -= 2
                        if depth <= 0:
                            ok = depth == 0
                            break
                    elif not (k2 in ('id', 'ws', 'num') or t2 in ('::', '*', '&', ',')):
                        break
                if ok:
                    end = items[x][2] + len(items[x][1])
                    out.append(('id', text[off:end], off))
                    i = x + 1
                    continue
        out.append(items[i])
        i += 1
    return out


class Body:
    """The function body as code tokens (whitespace and comments kept apart, for re-joining)."""

    def __init__(self, text):
        self.src = text
        self.items = merge_templates(text, tokenize(text))
        # a #pragma line inside the body is not code: its text stays where it is
        self.code = [i for i, (k, _, _) in enumerate(self.items) if k not in ('ws', 'comment', 'pp')]

    def t(self, j):
        """Text of the j-th code token, or '' outside."""
        return self.items[self.code[j]][1] if 0 <= j < len(self.code) else ''

    def k(self, j):
        return self.items[self.code[j]][0] if 0 <= j < len(self.code) else ''

    def match(self, j):
        """Index of the bracket matching the one at j."""
        t = self.t(j)
        if t in OPEN or t == '{':
            close = OPEN.get(t, '}')
            depth = 0
            for x in range(j, len(self.code)):
                if self.t(x) == t:
                    depth += 1
                elif self.t(x) == close:
                    depth -= 1
                    if depth == 0:
                        return x
        else:
            open_ = CLOSE.get(t, '{')
            depth = 0
            for x in range(j, -1, -1):
                if self.t(x) == t:
                    depth += 1
                elif self.t(x) == open_:
                    depth -= 1
                    if depth == 0:
                        return x
        return None

    def is_operand_end(self, j):
        t = self.t(j)
        return self.k(j) in ('id', 'num', 'string') and t not in KEYWORDS or t in (')', ']', '++', '--')

    def operand_left(self, j):
        """Start of the operand that ends at code token j, or None."""
        x = j
        while True:
            t = self.t(x)
            if t in CLOSE:
                m = self.match(x)
                if m is None:
                    return None
                x = m
                if self.k(x - 1) == 'id' and self.t(x - 1) not in KEYWORDS or self.t(x - 1) in (')', ']'):
                    x -= 1
                    continue
            elif t in ('++', '--'):
                x -= 1
                continue
            elif self.k(x) in ('id', 'num', 'string') and t not in KEYWORDS:
                pass
            else:
                return None
            if self.t(x - 1) in ('.', '->', '::'):
                x -= 2
                continue
            break
        # unary prefixes and casts: only where the token before them cannot end an operand
        while True:
            p = self.t(x - 1)
            if p in UNARY and not self.is_operand_end(x - 2):
                x -= 1
            elif p == ')' and self.is_cast(self.match(x - 1), x - 1) and not self.is_operand_end(self.match(x - 1) - 1):
                x = self.match(x - 1)
            else:
                return x

    def is_cast(self, a, b):
        if a is None:
            return False
        inner = [self.t(i) for i in range(a + 1, b)]
        if not inner or not all(re.match(r'^(\w+|\*|::|&)$', s) for s in inner):
            return False
        # a type: a built-in one, or a class name (the project's classes start with a capital)
        return inner[0] in TYPES or inner[0][:1].isupper()

    def operand_right(self, j):
        """End (inclusive) of the operand that starts at code token j, or None."""
        x = j
        while self.t(x) in UNARY or (self.t(x) == '(' and self.is_cast(x, self.match(x)) and
                                     self.is_operand_start(self.match(x) + 1)):
            x = self.match(x) + 1 if self.t(x) == '(' else x + 1
        t = self.t(x)
        if t == '(':
            x = self.match(x)
            if x is None:
                return None
        elif not (self.k(x) in ('id', 'num', 'string') and t not in KEYWORDS):
            return None
        while True:
            n = self.t(x + 1)
            if n in ('(', '['):
                x = self.match(x + 1)
                if x is None:
                    return None
            elif n in ('.', '->', '::') and self.k(x + 2) == 'id':
                x += 2
            elif n in ('++', '--'):
                x += 1
            else:
                return x

    def is_operand_start(self, j):
        t = self.t(j)
        return t in UNARY or t == '(' or self.k(j) in ('id', 'num', 'string') and t not in KEYWORDS

    def binary_ops(self):
        """Code token indices of binary operators (not unary, not inside templates' <>)."""
        out = []
        for j in range(1, len(self.code) - 1):
            t = self.t(j)
            if t in PREC and t not in ('?', ':') and self.is_operand_end(j - 1) and self.is_operand_start(j + 1) \
                    and not self.is_declarator(j):
                out.append(j)
        return out

    def is_declarator(self, j):
        """True for the * or & of a declaration such as `CFoo* p = ...` (not a product)."""
        if self.t(j) not in ('*', '&'):
            return False
        x = j - 1
        while self.t(x) in ('*', '&'):
            x -= 1
        while self.t(x - 1) == '::' and self.k(x - 2) == 'id':
            x -= 2
        typ = self.t(x)
        if self.k(x) != 'id' or not (typ in TYPES or typ[:1].isupper()):
            return False
        return self.t(x - 1) in ('', ';', '{', '}', '(', ',', 'const', ')', 'else')

    def declared(self, a, b):
        """The names a statement (code tokens a..b) declares, as in `CFoo* p = ...; int i, j;`."""
        names = set()
        t0 = self.t(a)
        if self.k(a) != 'id' or not (t0 in TYPES or t0[:1].isupper()):
            return names
        x = a + 1
        while self.t(x) in TYPES or self.t(x) in ('::',) or self.t(x - 1) == '::':
            x += 1
        while x <= b:
            while self.t(x) in ('*', '&', 'const'):
                x += 1
            if self.k(x) != 'id':
                break
            names.add(self.t(x))
            # skip to the next declarator at this depth
            depth = 0
            while x <= b and not (depth == 0 and self.t(x) == ','):
                depth += self.t(x) in ('(', '[') and 1 or self.t(x) in (')', ']') and -1 or 0
                x += 1
            x += 1
        return names

    def line_span(self, a, b):
        """span(a, b) grown to whole lines (with a trailing comment) when the statement has its own lines."""
        s, e = self.span(a, b)
        ls = self.src.rfind('\n', 0, s) + 1
        le = self.src.find('\n', e)
        le = len(self.src) if le < 0 else le
        rest = self.src[e:le].strip()
        if self.src[ls:s].strip() == '' and (rest == '' or rest.startswith('//')):
            return ls, le
        return None

    def triple(self, j):
        """(start, end) of `a OP b` around the operator at j, when the context allows a rewrite."""
        a = self.operand_left(j - 1)
        b = self.operand_right(j + 1)
        if a is None or b is None:
            return None
        p = PREC[self.t(j)]
        left, right = self.t(a - 1), self.t(b + 1)
        if left in PREC and PREC[left] >= p and self.is_operand_end(a - 2):
            return None
        if right in PREC and PREC[right] > p:
            return None
        if left in ('.', '->', '::') or right in ('(', '[', '.', '->', '::'):
            return None
        return a, b

    def text(self, a, b):
        """Source text of code tokens a..b inclusive (with what lies between them)."""
        lo, hi = self.items[self.code[a]][2], self.items[self.code[b]][2] + len(self.t(b))
        return self.src[lo:hi]

    def span(self, a, b):
        return self.items[self.code[a]][2], self.items[self.code[b]][2] + len(self.t(b))


def statements(body):
    """(start, end) code token ranges of simple statements and the block depth they sit at."""
    out, depth, paren, start = [], 0, 0, 0
    for j in range(len(body.code)):
        t = body.t(j)
        if t in ('(', '['):
            paren += 1
        elif t in (')', ']'):
            paren -= 1
        elif paren == 0 and t in ('{', '}'):
            depth += 1 if t == '{' else -1
            start = j + 1
        elif paren == 0 and t == ';':
            first = body.t(start)
            if start < j and first not in KEYWORDS and body.t(start + 1) != ':' and \
                    all(body.t(x) not in ('{', '}') for x in range(start, j)):
                out.append((start, j, depth))
            start = j + 1
        elif paren == 0 and t == ':' and body.t(start) in ('case', 'default'):
            start = j + 1  # a case label
        elif paren == 0 and t in ('else', 'do') and j == start:
            start = j + 1
        elif paren == 0 and t == ')' and body.t(body.match(j) - 1) in ('if', 'while', 'for', 'switch'):
            start = j + 1  # the statement after an unbraced condition
    return out


# ---------------------------------------------------------------------------------------------
# Rewrites: each takes (body text, rng) and returns new body text or None


def rw_swap_statements(src, rng):
    body = Body(src)
    sts = statements(body)
    pairs = [(x, y) for x, y in zip(sts, sts[1:])
             if x[2] == y[2] and y[0] == x[1] + 1 and body.t(x[0]) != 'return']
    if not pairs:
        return None
    (a0, a1, _), (b0, b1, _) = rng.choice(pairs)
    # a declaration cannot move below a statement that uses it
    used = {body.t(x) for x in range(b0, b1 + 1) if body.k(x) == 'id'}
    if body.declared(a0, a1) & used:
        return None
    l1, l2 = body.line_span(a0, a1), body.line_span(b0, b1)
    if l1 and l2 and l1[1] < l2[0]:
        (s1, e1), (s2, e2) = l1, l2  # whole lines, so a `// name guessed` stays with its statement
    else:
        (s1, e1), (s2, e2) = body.span(a0, a1), body.span(b0, b1)
    return src[:s1] + src[s2:e2] + src[e1:s2] + src[s1:e1] + src[e2:]


def _ops(src, want):
    body = Body(src)
    out = []
    for j in body.binary_ops():
        if want(body.t(j)):
            tr = body.triple(j)
            if tr:
                out.append((body, j, tr))
    return out


def rw_commute(src, rng):
    cands = _ops(src, lambda t: t in COMMUTATIVE)
    if not cands:
        return None
    body, j, (a, b) = rng.choice(cands)
    sa, ea = body.span(a, j - 1)
    sb, eb = body.span(j + 1, b)
    return src[:sa] + src[sb:eb] + src[ea:sb] + src[sa:ea] + src[eb:]


def rw_flip(src, rng):
    cands = _ops(src, lambda t: t in FLIP)
    if not cands:
        return None
    body, j, (a, b) = rng.choice(cands)
    sa, ea = body.span(a, j - 1)
    so, eo = body.span(j, j)
    sb, eb = body.span(j + 1, b)
    return src[:sa] + src[sb:eb] + src[ea:so] + FLIP[body.t(j)] + src[eo:sb] + src[sa:ea] + src[eb:]


def rw_add_parens(src, rng):
    cands = _ops(src, lambda t: t not in ('&&', '||'))
    cands = [c for c in cands if not (c[0].t(c[2][0] - 1) == '(' and c[0].t(c[2][1] + 1) == ')')]
    if not cands:
        return None
    body, j, (a, b) = rng.choice(cands)
    s, e = body.span(a, b)
    return src[:s] + '(' + src[s:e] + ')' + src[e:]


def rw_drop_parens(src, rng):
    body = Body(src)
    cands = []
    for j in range(len(body.code)):
        if body.t(j) != '(':
            continue
        prev = body.t(j - 1)
        if body.k(j - 1) == 'id' and prev not in ('return',) or prev in (')', ']'):
            continue  # a call, a cast's target or a control statement's condition
        m = body.match(j)
        if m is None or m - j < 4:
            continue
        inner = Body(body.text(j + 1, m - 1))
        ops = [x for x in inner.binary_ops() if inner.triple(x) == (0, len(inner.code) - 1)]
        if len(ops) != 1:
            continue
        p = PREC[inner.t(ops[0])]
        left, right = body.t(j - 1), body.t(m + 1)
        if left in PREC and PREC[left] >= p and body.is_operand_end(j - 2) or right in PREC and PREC[right] > p:
            continue
        if body.is_cast(j, m) or right in ('(', '[', '.', '->'):
            continue
        cands.append((j, m))
    if not cands:
        return None
    j, m = rng.choice(cands)
    s, e = body.span(j, m)
    return src[:s] + src[s + 1:e - 1] + src[e:]


def rw_compound(src, rng):
    body = Body(src)
    cands = []
    for s0, s1, _ in statements(body):
        ops = [x for x in range(s0, s1) if body.t(x) in ASSIGN]
        if len(ops) != 1:
            continue
        x = ops[0]
        if body.operand_left(x - 1) != s0:
            continue
        lhs = body.text(s0, x - 1)
        op = body.t(x)
        if op != '=' and op[:-1] in ('+', '-', '*', '/', '|', '&', '^'):
            # x op= e  ->  x = x op (e)
            rs, re_ = body.span(x + 1, s1 - 1)
            # parentheses only where precedence needs them: they change VC6's float code
            inner = Body(src[rs:re_])
            depth, low = 0, False
            for y in range(len(inner.code)):
                t = inner.t(y)
                depth += t in ('(', '[') and 1 or t in (')', ']') and -1 or 0
                if depth == 0 and y in inner.binary_ops() and PREC[t] <= PREC[op[:-1]]:
                    low = True
                if depth == 0 and t in ('?', ':') or depth == 0 and t in ASSIGN:
                    low = True
            rhs = '(' + src[rs:re_] + ')' if low else src[rs:re_]
            cands.append((body.span(x, x)[0], re_, f'= {lhs} {op[:-1]} {rhs}'))
        elif op == '=' and x + 1 < s1:
            # x = x op e  ->  x op= e
            n = s1 - (x + 1)
            ln = x - s0
            if n > ln + 1 and all(body.t(x + 1 + i) == body.t(s0 + i) for i in range(ln)):
                o = body.t(x + 1 + ln)
                if o in ('+', '-', '*', '/', '|', '&', '^'):
                    rs, re_ = body.span(x + 2 + ln, s1 - 1)
                    cands.append((body.span(x, x)[0], re_, f'{o}= {src[rs:re_]}'))
    if not cands:
        return None
    s, e, new = rng.choice(cands)
    return src[:s] + new + src[e:]


def rw_swap_if_else(src, rng):
    body = Body(src)
    cands = []
    for j in range(len(body.code)):
        if body.t(j) != 'if' or body.t(j - 1) == 'else' or body.t(j + 1) != '(':
            continue
        c1 = body.match(j + 1)
        if c1 is None or body.t(c1 + 1) != '{':
            continue
        b1 = body.match(c1 + 1)
        if b1 is None or body.t(b1 + 1) != 'else' or body.t(b1 + 2) != '{':
            continue
        b2 = body.match(b1 + 2)
        if b2 is None:
            continue
        cands.append((j, c1, b1, b2))
    if not cands:
        return None
    j, c1, b1, b2 = rng.choice(cands)
    cs, ce = body.span(j + 2, c1 - 1)
    cond = src[cs:ce]
    inner = Body(cond.strip())
    if inner.t(0) == '!' and inner.t(1) == '(' and inner.match(1) == len(inner.code) - 1:
        new_cond = cond.strip()[2:-1]
    else:
        new_cond = '!(' + cond + ')'
    t1 = src[body.span(c1 + 1, b1)[0]:body.span(c1 + 1, b1)[1]]
    t2 = src[body.span(b1 + 2, b2)[0]:body.span(b1 + 2, b2)[1]]
    s, e = body.span(j, b2)
    return src[:s] + f'if ({new_cond}) {t2} else {t1}' + src[e:]


INVERSE = {'<': '>=', '>': '<=', '<=': '>', '>=': '<', '==': '!=', '!=': '=='}
LOOSE = {'(', ',', '=', '&&', '||', 'return', '?', ':', '{', ';'}       # after these a comparison needs no ()


def indent_at(src, pos):
    ls = src.rfind('\n', 0, pos) + 1
    return src[ls:pos] if src[ls:pos].strip() == '' else ''


def rw_incdec(src, rng):
    """x++; against ++x;, x += 1; and x = x + 1; (and the same for --)"""
    body = Body(src)
    cands = []
    for s0, s1, _ in statements(body):
        t = [body.t(x) for x in range(s0, s1)]
        lhs = op = None
        if len(t) >= 2 and t[-1] in ('++', '--') and body.operand_left(s1 - 2) == s0:
            lhs, op = body.text(s0, s1 - 2), t[-1][0]
        elif len(t) >= 2 and t[0] in ('++', '--') and body.operand_right(s0 + 1) == s1 - 1:
            lhs, op = body.text(s0 + 1, s1 - 1), t[0][0]
        elif len(t) >= 3 and t[-2] in ('+=', '-=') and t[-1] == '1' and body.operand_left(s1 - 3) == s0:
            lhs, op = body.text(s0, s1 - 3), t[-2][0]
        elif '=' in t:
            x = s0 + t.index('=')
            n = x - s0
            if body.operand_left(x - 1) == s0 and s1 - x - 1 == n + 2 and t[-1] == '1' and t[-2] in ('+', '-') \
                    and t[n + 1:2 * n + 1] == t[:n]:
                lhs, op = body.text(s0, x - 1), t[-2]
        if lhs is None:
            continue
        forms = {f'{lhs}{op}{op}', f'{op}{op}{lhs}', f'{lhs} {op}= 1', f'{lhs} = {lhs} {op} 1'}
        forms.discard(body.text(s0, s1 - 1))
        cands.append((body.span(s0, s1 - 1), sorted(forms)))
    if not cands:
        return None
    (s, e), forms = rng.choice(cands)
    return src[:s] + rng.choice(forms) + src[e:]


def rw_negate(src, rng):
    """a < b against !(a >= b), both ways"""
    body = Body(src)
    cands = []
    for _, j, (a, b) in _ops(src, lambda t: t in INVERSE):
        s, e = body.span(a, b)
        sa, ea = body.span(a, j - 1)
        sb, eb = body.span(j + 1, b)
        cands.append((s, e, f'!({src[sa:ea]} {INVERSE[body.t(j)]} {src[sb:eb]})'))
    for j in range(len(body.code) - 1):
        if body.t(j) != '!' or body.t(j + 1) != '(' or body.is_operand_end(j - 1):
            continue
        m = body.match(j + 1)
        if m is None:
            continue
        inner = Body(body.text(j + 2, m - 1))
        ops = [x for x in inner.binary_ops() if inner.t(x) in INVERSE and inner.triple(x) == (0, len(inner.code) - 1)]
        if len(ops) != 1:
            continue
        x = ops[0]
        text = f'{inner.text(0, x - 1)} {INVERSE[inner.t(x)]} {inner.text(x + 1, len(inner.code) - 1)}'
        if body.t(j - 1) not in LOOSE or body.t(m + 1) not in (')', ';', ',', '&&', '||', '?', ':'):
            text = f'({text})'
        s, e = body.span(j, m)
        cands.append((s, e, text))
    # !(!(x)) is x
    for j in range(len(body.code) - 4):
        if body.t(j) == '!' and body.t(j + 1) == '(' and body.t(j + 2) == '!' and body.t(j + 3) == '(' \
                and not body.is_operand_end(j - 1):
            m1, m2 = body.match(j + 1), body.match(j + 3)
            if m1 is not None and m2 is not None and m2 + 1 == m1:
                text = body.text(j + 4, m2 - 1)
                if body.t(j - 1) not in LOOSE or body.t(m1 + 1) not in (')', ';', ',', '&&', '||', '?', ':'):
                    text = f'({text})'
                s, e = body.span(j, m1)
                cands.append((s, e, text))
    if not cands:
        return None
    s, e, text = rng.choice(cands)
    return src[:s] + text + src[e:]


def top_level(body, a, b, tok):
    """code token indices of TOK between a and b (inclusive) outside brackets"""
    out, depth = [], 0
    for x in range(a, b + 1):
        t = body.t(x)
        depth += t in ('(', '[') and 1 or t in (')', ']') and -1 or 0
        if depth == 0 and t == tok:
            out.append(x)
    return out


def rw_split_and(src, rng):
    """if (a && b) {..} against if (a) { if (b) {..} }, when there is no else"""
    body = Body(src)
    cands = []
    for j in range(len(body.code)):
        if body.t(j) != 'if' or body.t(j + 1) != '(':
            continue
        c1 = body.match(j + 1)
        if c1 is None or body.t(c1 + 1) != '{':
            continue
        b1 = body.match(c1 + 1)
        if b1 is None or body.t(b1 + 1) == 'else':
            continue
        ind = indent_at(src, body.span(j, j)[0])
        ands = top_level(body, j + 2, c1 - 1, '&&')
        if ands and not top_level(body, j + 2, c1 - 1, '||') and not top_level(body, j + 2, c1 - 1, '?'):
            x = rng.choice(ands)
            blk = src[body.span(c1 + 1, b1)[0]:body.span(c1 + 1, b1)[1]]
            new = (f'if ({body.text(j + 2, x - 1)}) {{\n{ind}    if ({body.text(x + 1, c1 - 1)}) '
                   + blk.replace('\n', '\n    ') + f'\n{ind}}}')
            cands.append((body.span(j, b1), new))
        # the other way: the block holds only an if without else
        k = c1 + 2
        if body.t(k) == 'if' and body.t(k + 1) == '(':
            ic = body.match(k + 1)
            if ic is not None and body.t(ic + 1) == '{':
                ib = body.match(ic + 1)
                if ib is not None and ib + 1 == b1:
                    def part(a, b):
                        t = body.text(a, b)
                        return f'({t})' if top_level(body, a, b, '||') or top_level(body, a, b, '?') else t
                    blk = src[body.span(ic + 1, ib)[0]:body.span(ic + 1, ib)[1]]
                    new = f'if ({part(j + 2, c1 - 1)} && {part(k + 2, ic - 1)}) ' + blk.replace('\n    ', '\n')
                    cands.append((body.span(j, b1), new))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


def rw_bool_cond(src, rng):
    """if (c) against bool cond = c; if (cond): VC6 orders the blocks differently"""
    body = Body(src)
    names = {body.t(x) for x in range(len(body.code)) if body.k(x) == 'id'}
    name = next((n for n in ('cond', 'cond2', 'cond3', 'test', 'ok') if n not in names), None)
    cands = []
    for j in range(len(body.code) if name else 0):
        # not a while: its condition would be computed once
        if body.t(j) != 'if' or body.t(j + 1) != '(' or j > 0 and body.t(j - 1) not in ('{', '}', ';'):
            continue
        c1 = body.match(j + 1)
        if c1 is None or c1 - j < 3:
            continue
        cond = body.text(j + 2, c1 - 1)
        if re.fullmatch(r'\w+', cond):
            continue
        s = body.span(j, j)[0]
        ind = indent_at(src, s)
        cands.append((s, body.span(j + 2, c1 - 1), cond, ind))
    # the other way: `bool x = c; if (x)` with x used nowhere else
    sts = statements(body)
    for s0, s1, _ in sts:
        if body.t(s0) != 'bool' or body.k(s0 + 1) != 'id' or body.t(s0 + 2) != '=':
            continue
        v = body.t(s0 + 1)
        if body.t(s1 + 1) == 'if' and body.t(s1 + 2) == '(' and body.t(s1 + 3) == v and body.t(s1 + 4) == ')' and \
                sum(body.t(x) == v for x in range(len(body.code))) == 2:
            cond = body.text(s0 + 3, s1 - 1)
            cands.append(('inline', body.line_span(s0, s1) or body.span(s0, s1), body.span(s1 + 3, s1 + 3), cond))
    if not cands:
        return None
    pick = rng.choice(cands)
    if pick[0] == 'inline':
        _, (ds, de), (vs, ve), cond = pick
        if '?' in cond or '=' in cond.replace('==', '').replace('!=', '').replace('<=', '').replace('>=', ''):
            cond = f'({cond})'
        de = de + 1 if src[de:de + 1] == '\n' else de
        return src[:ds] + src[de:vs] + cond + src[ve:]
    s, (cs, ce), cond, ind = pick
    return src[:s] + f'bool {name} = {cond};\n{ind}' + src[s:cs] + name + src[ce:]


def block_end(body, j):
    """index of the } that closes the block holding code token j (len(code) at the top level)"""
    depth = 0
    for x in range(j, len(body.code)):
        t = body.t(x)
        if t == '{':
            depth += 1
        elif t == '}':
            if depth == 0:
                return x
            depth -= 1
    return len(body.code)


def rw_block(src, rng):
    """{ } around one to three statements whose declarations are not used after them, or a
    bare { } taken away: a local in its own block can get another stack slot"""
    body = Body(src)
    sts = statements(body)
    cands = []
    for i, (a0, _, dep) in enumerate(sts):
        if body.t(a0 - 1) not in ('{', '}', ';') or body.t(a0) == 'return':
            continue
        run = [sts[i]]
        for nxt in sts[i + 1:i + 3]:
            if nxt[2] != dep or nxt[0] != run[-1][1] + 1 or body.t(nxt[0]) == 'return':
                break
            run.append(nxt)
        run = run[:rng.randint(1, len(run))]
        z = run[-1][1]
        if body.t(a0 - 1) == '{' and body.t(z + 1) == '}':
            continue
        names = set().union(*(body.declared(x, y) for x, y, _ in run))
        end = block_end(body, z + 1)
        if names & {body.t(x) for x in range(z + 1, end) if body.k(x) == 'id'}:
            continue
        cands.append(('wrap', a0, z))
    for j in range(1, len(body.code)):
        if body.t(j) == '{' and body.t(j - 1) in ('{', '}', ';'):
            m = body.match(j)
            if m is not None:
                cands.append(('unwrap', j, m))
    if not cands:
        return None
    kind, a, b = rng.choice(cands)
    if kind == 'unwrap':
        (s1, e1), (s2, e2) = body.line_span(a, a) or body.span(a, a), body.line_span(b, b) or body.span(b, b)
        if src[e2:e2 + 1] == '\n' and body.line_span(b, b):
            e2 += 1                 # the brace's own line goes, not only the brace
        if src[e1:e1 + 1] == '\n' and body.line_span(a, a):
            e1 += 1
        return src[:s1] + src[e1:s2] + src[e2:]
    span = body.line_span(a, b)
    if span:
        s, e = span
        ind = indent_at(src, body.span(a, a)[0])
        return src[:s] + f'{ind}{{\n' + src[s:e] + f'\n{ind}}}' + src[e:]
    s, e = body.span(a, b)
    return src[:s] + '{ ' + src[s:e] + ' }' + src[e:]


def rw_split_decl(src, rng):
    """int x = e; against int x; x = e; (built-in types and pointers only: a class would be
    constructed and then assigned)"""
    body = Body(src)
    sts = statements(body)
    cands = []
    for i, (s0, s1, _) in enumerate(sts):
        names = body.declared(s0, s1 - 1)
        if len(names) != 1 or top_level(body, s0, s1 - 1, ','):
            continue
        name = next(iter(names))
        t = [body.t(x) for x in range(s0, s1)]
        if name not in t or 'const' in t or 'static' in t or '[' in t[:t.index(name)]:
            continue
        x = s0 + t.index(name)
        pointer = body.t(x - 1) == '*'
        if not (pointer or t[0] in TYPES):
            continue
        if body.t(x + 1) == '=':
            ind = indent_at(src, body.span(s0, s0)[0])
            new = f'{body.text(s0, x)};\n{ind or " "}{name} = {body.text(x + 2, s1 - 1)}'
            cands.append((body.span(s0, s1 - 1), new))
        elif x + 1 == s1 and i + 1 < len(sts):
            n0, n1, _ = sts[i + 1]
            if n0 == s1 + 1 and body.t(n0) == name and body.t(n0 + 1) == '=' and \
                    name not in {body.t(y) for y in range(n0 + 2, n1)}:
                new = f'{body.text(s0, x)} = {body.text(n0 + 2, n1 - 1)}'
                cands.append(((body.span(s0, s0)[0], body.span(n1 - 1, n1 - 1)[1]), new))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


TERNARY_STOP = {'(', '[', ',', ';', '{', '}', 'return', '?', ':', ''} | ASSIGN
TIGHT_END = {')', ';', ',', '&&', '||', '?', ':', ']'}  # after these a ?: or comparison needs no ()


def ternaries(body):
    """[(c, q, k, e)] of each `c ? a : b`: condition c..q-1, true part q+1..k-1, false part k+1..e."""
    out = []
    for q in range(len(body.code)):
        if body.t(q) != '?':
            continue
        c = q - 1
        while body.t(c) not in TERNARY_STOP:
            if body.t(c) in CLOSE:
                m = body.match(c)
                if m is None:
                    break
                c = m
            c -= 1
        c += 1
        k, depth, nested = None, 0, 0
        for x in range(q + 1, len(body.code)):
            t = body.t(x)
            if t in ('(', '['):
                depth += 1
            elif t in (')', ']'):
                depth -= 1
                if depth < 0:
                    break
            elif depth == 0 and t == '?':
                nested += 1
            elif depth == 0 and t == ':':
                if nested == 0:
                    k = x
                    break
                nested -= 1
            elif depth == 0 and t in (';', ',', '{', '}'):
                break
        if k is None or c >= q or k == q + 1:
            continue
        e, depth, nested = k + 1, 0, 0
        while e < len(body.code):
            t = body.t(e)
            if t in ('(', '['):
                depth += 1
            elif t in (')', ']'):
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and t == '?':
                nested += 1
            elif depth == 0 and t == ':':
                if nested == 0:
                    break
                nested -= 1
            elif depth == 0 and t in (';', ',', '{', '}'):
                break
            e += 1
        if e - 1 > k:
            out.append((c, q, k, e - 1))
    return out


def needs_parens(text):
    """True when TEXT, put next to other operators, could read differently: it has a top-level
    operator, ?: or assignment"""
    inner = Body(text)
    if not inner.code:
        return False
    return inner.operand_right(0) != len(inner.code) - 1


def wrap(text):
    return f'({text})' if needs_parens(text) else text


def rw_ternary_swap(src, rng):
    """c ? a : b against !(c) ? b : a: VC6 puts the true part first"""
    body = Body(src)
    cands = ternaries(body)
    if not cands:
        return None
    c, q, k, e = rng.choice(cands)
    cond = body.text(c, q - 1)
    inner = Body(cond)
    if inner.t(0) == '!' and inner.t(1) == '(' and inner.match(1) == len(inner.code) - 1:
        new_cond = inner.text(2, len(inner.code) - 2)
    elif inner.t(0) == '!' and inner.operand_right(1) == len(inner.code) - 1:
        new_cond = inner.text(1, len(inner.code) - 1)
    else:
        new_cond = f'!{wrap(cond)}'
    a, b = body.text(q + 1, k - 1), body.text(k + 1, e)
    s, end = body.span(c, e)
    return src[:s] + f'{new_cond} ? {b} : {a}' + src[end:]


def stmt_start(body, j):
    """code token index of the start of the statement that ends at the ; at j"""
    x, depth = j - 1, 0
    while x >= 0:
        t = body.t(x)
        if t in (')', ']'):
            depth += 1
        elif t in ('(', '['):
            depth -= 1
        elif depth == 0 and t in (';', '{', '}'):
            break
        x -= 1
    return x + 1


def branch(body, j):
    """(first, last) code tokens of the one statement inside the branch starting at j (`{ s; }` or
    `s;`), and the index of the branch's last token; None when it is not one simple statement"""
    if body.t(j) == '{':
        m = body.match(j)
        if m is None or body.t(m - 1) != ';' or stmt_start(body, m - 1) != j + 1:
            return None
        return (j + 1, m - 2), m
    x, depth = j, 0
    while x < len(body.code):
        t = body.t(x)
        if t in ('(', '['):
            depth += 1
        elif t in (')', ']'):
            depth -= 1
        elif depth == 0 and t in ('{', '}'):
            return None
        elif depth == 0 and t == ';':
            return (j, x - 1), x
        x += 1
    return None


def lhs_assign(body, a, b):
    """(lhs, rhs) texts of `lhs = rhs` in code tokens a..b, with the one = at the top level"""
    eq = top_level(body, a, b, '=')
    if len(eq) != 1 or any(top_level(body, a, b, op) for op in ASSIGN - {'='}):
        return None
    x = eq[0]
    if x == a or x == b or body.operand_left(x - 1) != a:
        return None
    return body.text(a, x - 1), body.text(x + 1, b)


def rw_ternary_if(src, rng):
    """x = c ? a : b; and return c ? a : b; against if (c) {..} else {..}, both ways"""
    body = Body(src)
    cands = []
    for c, q, k, e in ternaries(body):
        if body.t(e + 1) != ';' or body.t(c - 1) not in ('=', 'return'):
            continue
        s0 = stmt_start(body, e + 1)
        if body.t(s0 - 1) not in ('{', '}', ';'):
            continue
        ind = indent_at(src, body.span(s0, s0)[0])
        cond, a, b = body.text(c, q - 1), body.text(q + 1, k - 1), body.text(k + 1, e)
        if body.t(s0) == 'return' and s0 + 1 == c:
            new = f'if ({cond}) {{\n{ind}    return {a};\n{ind}}}\n{ind}return {b};'
        else:
            lr = lhs_assign(body, s0, e)
            if lr is None or body.declared(s0, e) or top_level(body, s0, c - 1, '=') != [c - 1]:
                continue
            lhs = lr[0]
            new = (f'if ({cond}) {{\n{ind}    {lhs} = {a};\n{ind}}} else {{\n{ind}    {lhs} = {b};\n{ind}}}')
        cands.append((body.span(s0, e + 1), new))
    # the other way
    for j in range(len(body.code)):
        if body.t(j) != 'if' or body.t(j + 1) != '(' or body.t(j - 1) not in ('{', '}', ';'):
            continue
        c1 = body.match(j + 1)
        if c1 is None:
            continue
        t = branch(body, c1 + 1)
        if t is None:
            continue
        (t0, t1), tend = t
        cond = body.text(j + 2, c1 - 1)
        if body.t(tend + 1) == 'else':
            f = branch(body, tend + 2)
            if f is None:
                continue
            (f0, f1), fend = f
            if body.t(t0) == 'return' and body.t(f0) == 'return' and t1 > t0 and f1 > f0:
                new = f'return {wrap(cond)} ? {wrap(body.text(t0 + 1, t1))} : {wrap(body.text(f0 + 1, f1))};'
            else:
                l1, l2 = lhs_assign(body, t0, t1), lhs_assign(body, f0, f1)
                if not l1 or not l2 or l1[0] != l2[0] or body.declared(t0, t1):
                    continue
                new = f'{l1[0]} = {wrap(cond)} ? {wrap(l1[1])} : {wrap(l2[1])};'
            cands.append((body.span(j, fend), new))
        elif body.t(t0) == 'return' and t1 > t0 and body.t(tend + 1) == 'return':
            r1 = tend + 1
            while r1 < len(body.code) and body.t(r1) != ';':
                r1 += 1
            if r1 > tend + 2 and body.t(r1) == ';':
                new = (f'return {wrap(cond)} ? {wrap(body.text(t0 + 1, t1))} : '
                       f'{wrap(body.text(tend + 2, r1 - 1))};')
                cands.append((body.span(j, r1), new))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


def call_parts(body, a, b):
    """(callee, [args]) when code tokens a..b are one call `callee(args)`"""
    if body.t(b) != ')':
        return None
    m = body.match(b)
    if m is None or m <= a or body.operand_right(a) != b:
        return None
    if any(body.t(x) in ('(', '?') for x in range(a, m)):
        return None
    commas = top_level(body, m + 1, b - 1, ',')
    bounds = [m] + commas + [b]
    args = [(bounds[i] + 1, bounds[i + 1] - 1) for i in range(len(bounds) - 1)]
    if any(x > y for x, y in args):
        return None
    return body.text(a, m - 1), [body.text(x, y) for x, y in args], args


def rw_ternary_call(src, rng):
    """c ? f(a) : f(b) against f(c ? a : b): the first branches, the second does not"""
    body = Body(src)
    cands = []
    for c, q, k, e in ternaries(body):
        p1, p2 = call_parts(body, q + 1, k - 1), call_parts(body, k + 1, e)
        if not p1 or not p2 or p1[0] != p2[0] or len(p1[1]) != len(p2[1]):
            continue
        diff = [i for i, (x, y) in enumerate(zip(p1[1], p2[1])) if x != y]
        if len(diff) != 1:
            continue
        i = diff[0]
        args = list(p1[1])
        args[i] = f'{wrap(body.text(c, q - 1))} ? {wrap(p1[1][i])} : {wrap(p2[1][i])}'
        new = f'{p1[0]}({", ".join(args)})'
        cands.append((body.span(c, e), new))
    # the other way: an argument that is a whole ?:
    tern = {(c, e): (q, k) for c, q, k, e in ternaries(body)}
    for j in range(1, len(body.code)):
        if body.t(j) != '(' or not (body.k(j - 1) == 'id' and body.t(j - 1) not in KEYWORDS):
            continue
        start = body.operand_left(j - 1)
        m = body.match(j)
        if start is None or m is None or body.k(start - 1) == 'id' and body.t(start - 1) not in KEYWORDS \
                or body.t(start - 1) in ('*', '&') and body.is_declarator(start - 1):
            continue
        p = call_parts(body, start, m)
        if not p:
            continue
        callee, args, ranges = p
        for i, (x, y) in enumerate(ranges):
            if (x, y) not in tern:
                continue
            q, k = tern[(x, y)]
            a1, a2 = list(args), list(args)
            a1[i], a2[i] = body.text(q + 1, k - 1), body.text(k + 1, y)
            new = f'{wrap(body.text(x, q - 1))} ? {callee}({", ".join(a1)}) : {callee}({", ".join(a2)})'
            if body.t(start - 1) not in LOOSE or body.t(m + 1) not in TIGHT_END:
                new = f'({new})'
            cands.append((body.span(start, m), new))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


JUMPS = ('return', 'break', 'continue')


def rw_early_return(src, rng):
    """if (c) {.. return;} else {B} against if (c) {.. return;} B: an early return against an else"""
    body = Body(src)
    cands = []
    for j in range(len(body.code)):
        if body.t(j) != 'if' or body.t(j + 1) != '(' or body.t(j - 1) not in ('{', '}', ';'):
            continue
        c1 = body.match(j + 1)
        if c1 is None or body.t(c1 + 1) != '{':
            continue
        b1 = body.match(c1 + 1)
        if b1 is None or body.t(b1 - 1) != ';' or body.t(stmt_start(body, b1 - 1)) not in JUMPS:
            continue
        ind = indent_at(src, body.span(j, j)[0])
        if body.t(b1 + 1) == 'else':
            es, ee = body.span(b1 + 1, b1 + 1)
            if body.t(b1 + 2) == 'if':
                cands.append((body.span(b1, b1)[1], body.span(b1 + 2, b1 + 2)[0], f'\n{ind}'))
            elif body.t(b1 + 2) == '{':
                b2 = body.match(b1 + 2)
                if b2 is None:
                    continue
                inner = src[body.span(b1 + 2, b1 + 2)[1]:body.span(b2, b2)[0]]
                inner = inner.replace('\n    ', '\n').rstrip()
                if inner.strip():
                    cands.append((body.span(b1, b1)[1], body.span(b2, b2)[1], inner))
        else:
            end = block_end(body, b1 + 1)
            if end <= b1 + 1:
                continue
            rest = range(b1 + 1, end)
            if any(body.t(x) in ('case', 'default') for x in rest) or (end < len(body.code) and
                                                                       body.t(end) != '}'):
                continue
            s, e = body.span(b1, b1)[1], body.span(end - 1, end - 1)[1]
            if '#' in src[s:e]:
                continue        # a preprocessor line does not move into a block
            text = re.sub(r'\n(?=[^\n])', '\n    ', src[s:e])
            if '\n' not in src[s:e]:
                text = ' ' + text.strip() + ' '
                cands.append((s, e, f' else {{{text}}}'))
            else:
                cands.append((s, e, f' else {{{text}\n{ind}}}'))
    if not cands:
        return None
    s, e, new = rng.choice(cands)
    return src[:s] + new + src[e:]


def used_at(body, name, a, b):
    """code token indices of NAME between a and b, as a variable (not a member)"""
    return [x for x in range(a, b + 1) if body.t(x) == name and body.t(x - 1) not in ('.', '->', '::')]


def modified(body, name, a, b):
    """True when NAME may be written between code tokens a and b"""
    for x in used_at(body, name, a, b):
        if body.t(x + 1) in ASSIGN or body.t(x + 1) in ('++', '--') or body.t(x - 1) in ('++', '--', '&'):
            return True
    return False


def has_effects(body, a, b, calls=False):
    """an assignment, ++, -- (or with CALLS a call) between code tokens a and b"""
    for x in range(a, b + 1):
        t = body.t(x)
        if t in ASSIGN or t in ('++', '--', 'new', 'delete'):
            return True
        if calls and t == '(' and (body.k(x - 1) == 'id' and body.t(x - 1) not in KEYWORDS
                                   or body.t(x - 1) == ')'):
            return True
    return False


def simple_decl(body, s0, s1):
    """(type end, name, = index or None) of a declaration of one built-in or pointer local `T x = e;`"""
    names = body.declared(s0, s1 - 1)
    if len(names) != 1 or top_level(body, s0, s1 - 1, ','):
        return None
    name = next(iter(names))
    t = [body.t(x) for x in range(s0, s1)]
    if name not in t or 'static' in t[:t.index(name)] or '[' in t:
        return None
    x = s0 + t.index(name)
    if not (body.t(x - 1) == '*' or t[0] in TYPES or t[0] == 'const' and t[1] in TYPES):
        return None
    if body.t(x + 1) == '=':
        return x - 1, name, x + 1
    if x + 1 == s1:
        return x - 1, name, None
    return None


TEMP_NAMES = ('t', 't2', 'tmp', 'tmp2', 'tmp3', 'value', 'temp')


def rw_temp(src, rng):
    """a local used once put back into its use, or a sub-expression of a float or integer
    declaration in a named local of its own: a named local can make the frame"""
    body = Body(src)
    sts = statements(body)
    cands = []
    for i, (s0, s1, _) in enumerate(sts):
        if body.t(s0 - 1) not in ('{', '}', ';'):
            continue
        d = simple_decl(body, s0, s1)
        if not d or d[2] is None:
            continue
        tend, name, eq = d
        end = block_end(body, s1 + 1)
        uses = used_at(body, name, s1 + 1, end - 1)
        if len(uses) != 1 or modified(body, name, s1 + 1, end - 1) or has_effects(body, eq + 1, s1 - 1):
            continue
        u = uses[0]
        between = range(s1 + 1, u)
        calls = has_effects(body, eq + 1, s1 - 1, calls=True)
        if any(body.t(x) in ('for', 'while', 'do') for x in between):
            continue
        if calls and any(body.t(x) == ';' for x in between):
            continue
        ids = {body.t(x) for x in range(eq + 1, s1) if body.k(x) == 'id'}
        if any(modified(body, n, s1 + 1, u) for n in ids):
            continue
        expr = body.text(eq + 1, s1 - 1)
        if body.t(u + 1) in ('.', '->', '[', '(', '++', '--') and Body(expr).t(0) in UNARY | {'('}:
            expr = f'({expr})'      # (T*) p->x is not ((T*) p)->x
        elif body.t(u - 1) not in LOOSE or body.t(u + 1) not in TIGHT_END:
            expr = wrap(expr)
        us, ue = body.span(u, u)
        ds, de = body.line_span(s0, s1) or body.span(s0, s1)
        if src[de:de + 1] == '\n':
            de += 1
        cands.append((ds, de, us, ue, expr))
    names = {body.t(x) for x in range(len(body.code)) if body.k(x) == 'id'}
    tmp = next((n for n in TEMP_NAMES if n not in names), None)
    types = {}
    for s0, s1, _ in sts:
        d = simple_decl(body, s0, s1)
        if d and body.t(d[0]) != '*':
            types[d[1]] = body.text(s0, d[0]).replace('const ', '')
    for s0, s1, _ in sts if tmp else ():
        if body.t(s0 - 1) not in ('{', '}', ';'):
            continue
        d = simple_decl(body, s0, s1)
        if d and d[2] is not None and body.t(d[0]) != '*':
            typ, a = body.text(s0, d[0]).replace('const ', ''), d[2] + 1
        elif body.t(s0) in types and body.t(s0 + 1) == '=':
            typ, a = types[body.t(s0)], s0 + 2
        else:
            continue
        floaty = typ in ('float', 'double')
        rhs = [body.t(x) for x in range(a, s1)]
        if not floaty and any(re.search(r'[.eEfF]', t) and body.k(a + n) == 'num' for n, t in enumerate(rhs)):
            continue
        inner = Body(body.text(a, s1 - 1))
        for j in inner.binary_ops():
            if inner.t(j) not in ('+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>'):
                continue
            tr = inner.triple(j)
            if not tr or tr == (0, len(inner.code) - 1) or tr[1] - tr[0] < 2:
                continue
            if not floaty and inner.t(j) in ('/', '%') and has_effects(inner, tr[0], tr[1], calls=True):
                continue
            off = body.span(a, a)[0]
            ss, se = inner.span(*tr)
            if inner.t(tr[0] - 1) == '(' and inner.t(tr[1] + 1) == ')' and not inner.is_operand_end(tr[0] - 2):
                ss, se = inner.span(tr[0] - 1, tr[1] + 1)
            cands.append(('name', body.span(s0, s0)[0], off + ss, off + se, typ))
    if not cands:
        return None
    pick = rng.choice(cands)
    if pick[0] == 'name':
        _, at, ss, se, typ = pick
        ind = indent_at(src, at)
        return (src[:at] + f'{typ} {tmp} = {src[ss:se]};\n{ind or " "}' + src[at:ss] + tmp + src[se:])
    ds, de, us, ue, expr = pick
    return src[:ds] + src[de:us] + expr + src[ue:]


def rw_copy_init(src, rng):
    """T b = a; (a set from e and not changed since) against T b = e;: VC6 gives the two
    different registers or slots"""
    body = Body(src)
    sts = statements(body)
    decls = []
    for s0, s1, _ in sts:
        d = simple_decl(body, s0, s1)
        if d and d[2] is not None and not has_effects(body, d[2] + 1, s1 - 1, calls=True):
            decls.append((s0, s1, d[1], d[2], body.text(s0, d[0])))
    cands = []
    for i, (s0, s1, name, eq, typ) in enumerate(decls):
        init = body.text(eq + 1, s1 - 1)
        for t0, t1, other, eq2, typ2 in decls[i + 1:]:
            if typ2 != typ or block_end(body, s1 + 1) < t1 or modified(body, name, s1 + 1, t0):
                continue
            ids = {body.t(x) for x in range(eq + 1, s1) if body.k(x) == 'id'}
            if any(modified(body, n, s1 + 1, t0) for n in ids):
                continue
            if eq2 + 2 == t1 and body.t(eq2 + 1) == name:
                cands.append((body.span(eq2 + 1, eq2 + 1), init))
            elif body.text(eq2 + 1, t1 - 1) == init:
                cands.append((body.span(eq2 + 1, t1 - 1), name))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


SIGN = {'int': 'unsigned int', 'unsigned int': 'int', 'unsigned': 'int', 'char': 'unsigned char',
        'unsigned char': 'char', 'short': 'unsigned short', 'unsigned short': 'short',
        'long': 'unsigned long', 'unsigned long': 'long', 'signed char': 'unsigned char'}
INTWORDS = {'int', 'unsigned', 'signed', 'char', 'short', 'long'}


def rw_sign(src, rng):
    """signed against unsigned in a local's declaration or a cast"""
    body = Body(src)
    cands = []
    j = 0
    while j < len(body.code):
        if body.t(j) in INTWORDS and body.t(j - 1) not in INTWORDS:
            x = j
            while body.t(x + 1) in INTWORDS:
                x += 1
            words = ' '.join(body.t(y) for y in range(j, x + 1))
            nxt, prev = body.t(x + 1), body.t(j - 1)
            # values only: a pointer to unsigned would not take the same pointers
            if words in SIGN and (nxt == ')' and prev == '(' or body.k(x + 1) == 'id' and body.t(x + 2) != '[') \
                    and prev in ('{', '}', ';', '(', ')', 'else', 'static'):
                cands.append((body.span(j, x), SIGN[words]))
            j = x + 1
        else:
            j += 1
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


def rw_zero_test(src, rng):
    """!p against p == 0, if (p) against if (p != 0), and .empty() against .size() == 0"""
    body = Body(src)
    cands = []
    for j in range(len(body.code) - 1):
        t = body.t(j)
        if t == '!' and not body.is_operand_end(j - 1):
            m = body.operand_right(j + 1)
            if m is None:
                continue
            # !x.empty() is x.size() != 0
            if body.t(m) == ')' and body.t(m - 1) == '(' and body.t(m - 2) == 'empty' and body.t(m - 3) in ('.', '->'):
                new = f'{body.text(j + 1, m - 4)}{body.t(m - 3)}size() != 0'
            else:
                new = f'{body.text(j + 1, m)} == 0'
            if body.t(j - 1) not in LOOSE or body.t(m + 1) not in TIGHT_END:
                new = f'({new})'
            cands.append((body.span(j, m), new))
        elif t in ('if', 'while') and body.t(j + 1) == '(':
            c1 = body.match(j + 1)
            if c1 is not None and c1 > j + 2 and body.operand_right(j + 2) == c1 - 1 and body.t(j + 2) != '!' \
                    and not (body.t(c1 - 1) == ')' and body.t(c1 - 3) in ('empty',)):
                cands.append((body.span(j + 2, c1 - 1), f'{body.text(j + 2, c1 - 1)} != 0'))
        elif t == 'empty' and body.t(j - 1) in ('.', '->') and body.t(j + 1) == '(' and body.t(j + 2) == ')':
            a = body.operand_left(j - 2)
            if a is None or body.t(a - 1) == '!':
                continue        # !x.empty() is the ! case above
            new = f'{body.text(a, j - 1)}size() == 0'
            if body.t(a - 1) not in LOOSE or body.t(j + 3) not in TIGHT_END:
                new = f'({new})'
            cands.append((body.span(a, j + 2), new))
    for j in body.binary_ops():
        if body.t(j) not in ('==', '!=') or body.t(j + 1) not in ('0', 'NULL') or body.t(j + 2) in ('.', '->', '['):
            continue
        a = body.operand_left(j - 1)
        if a is None or body.t(a - 1) in PREC and body.is_operand_end(a - 2):
            continue
        lhs = body.text(a, j - 1)
        inner = Body(lhs)
        n = len(inner.code)
        if n >= 5 and inner.t(n - 1) == ')' and inner.t(n - 2) == '(' and inner.t(n - 3) == 'size' \
                and inner.t(n - 4) in ('.', '->'):
            base = inner.text(0, n - 4)
            new = f'{base}empty()' if body.t(j) == '==' else f'!{base}empty()'
        elif body.t(j) == '==':
            new = f'!{wrap(lhs)}'
        elif body.t(a - 1) in LOOSE and body.t(j + 2) in TIGHT_END:
            new = lhs
        else:
            new = wrap(lhs)
        cands.append((body.span(a, j + 1), new))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


def rw_for_step(src, rng):
    """for (..; ..; i++) against ++i and i += 1: it++ on an iterator costs inline budget"""
    body = Body(src)
    cands = []
    for j in range(len(body.code)):
        if body.t(j) != 'for' or body.t(j + 1) != '(':
            continue
        c1 = body.match(j + 1)
        semis = top_level(body, j + 2, c1 - 1, ';') if c1 else []
        if len(semis) != 2 or semis[1] + 1 > c1 - 1:
            continue
        a, b = semis[1] + 1, c1 - 1
        t = [body.t(x) for x in range(a, b + 1)]
        lhs = None
        if len(t) >= 2 and t[-1] in ('++', '--') and body.operand_left(b - 1) == a:
            lhs, op = body.text(a, b - 1), t[-1][0]
        elif len(t) >= 2 and t[0] in ('++', '--') and body.operand_right(a + 1) == b:
            lhs, op = body.text(a + 1, b), t[0][0]
        elif len(t) >= 3 and t[-2] in ('+=', '-=') and t[-1] == '1' and body.operand_left(b - 2) == a:
            lhs, op = body.text(a, b - 2), t[-2][0]
        if lhs is None:
            continue
        forms = {f'{lhs}{op}{op}', f'{op}{op}{lhs}'}
        if body.t(j + 2) in TYPES or t[-1] == '1':
            forms.add(f'{lhs} {op}= 1')     # not on an iterator: a list's has no +=
        forms.discard(body.text(a, b))
        cands.append((body.span(a, b), sorted(forms)))
    if not cands:
        return None
    (s, e), forms = rng.choice(cands)
    return src[:s] + rng.choice(forms) + src[e:]


def rw_float_suffix(src, rng):
    """0.5f against 0.5: a double constant makes the sum double"""
    body = Body(src)
    cands = []
    for j in range(len(body.code)):
        t = body.t(j)
        if body.k(j) != 'num' or t.lower().startswith('0x') or not re.search(r'[.eE]', t):
            continue
        new = t[:-1] if t[-1] in 'fF' else t + 'f'
        if new.endswith('.'):
            new += '0'
        cands.append((body.span(j, j), new))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


def block_start(body, j):
    """index of the { that opens the block holding code token j (-1 at the top level)"""
    depth = 0
    for x in range(j - 1, -1, -1):
        t = body.t(x)
        if t == '}':
            depth += 1
        elif t == '{':
            if depth == 0:
                return x
            depth -= 1
    return -1


def rw_move_decl(src, rng):
    """a declaration without a value moved to the top of its block, or down to just before the
    statement that first uses it: the scope of a local picks its stack slot"""
    body = Body(src)
    sts = statements(body)
    cands = []
    for i, (s0, s1, dep) in enumerate(sts):
        if body.t(s0 - 1) not in ('{', '}', ';'):
            continue
        d = simple_decl(body, s0, s1)
        if not d or d[2] is not None:
            continue
        name = d[1]
        top = block_start(body, s0)
        end = block_end(body, s1 + 1)
        here = body.line_span(s0, s1) or body.span(s0, s1)
        # up: right after the {
        if top + 1 < s0 and body.t(s0 - 1) != '{':
            pos = top + 1
            if body.t(pos) not in ('case', 'default') and not any(body.t(x) in ('case', 'default') for x in range(pos, s0)):
                cands.append((here, pos))
        # down: before the statement of this block that holds the first use
        uses = used_at(body, name, s1 + 1, end - 1)
        if uses:
            later = [x for x, y, _ in sts if s1 < x <= uses[0] and block_start(body, x) == top and
                     block_end(body, x) == end and body.t(x - 1) in (';', '}', '{')]
            # the statement must hold the use itself: no compound statement in between
            later = [x for x in later if not any(body.t(y) in ('{', 'if', 'for', 'while', 'do', 'switch', 'case')
                                                 for y in range(x, uses[0]))]
            if later and later[-1] != s1 + 1:
                cands.append((here, later[-1]))
    if not cands:
        return None
    (s, e), pos = rng.choice(cands)
    decl = src[s:e].strip()
    at = body.span(pos, pos)[0]
    line_at = src.rfind('\n', 0, at) + 1
    if src[s - 1:s] in ('\n', '') and src[line_at:at].strip() == '':
        # whole lines: the declaration's line goes before POS's line, in POS's indent
        if src[e:e + 1] == '\n':
            e += 1
        new_line = src[line_at:at] + decl + '\n'
        if line_at < s:
            return src[:line_at] + new_line + src[line_at:s] + src[e:]
        return src[:s] + src[e:line_at] + new_line + src[line_at:]
    if at < s:
        return src[:at] + decl + ' ' + src[at:s] + src[e:]
    return src[:s] + src[e:at] + decl + ' ' + src[at:]


STARTS = ('', '{', '}', ';')    # what stands before a statement that has a place for one more
STEP_OPS = ('+', '-', '*', '/', '%', '&', '|', '^', '<<', '>>')


def unwrap(text):
    """text without the brackets round the whole of it"""
    b = Body(text)
    while b.t(0) == '(' and b.match(0) == len(b.code) - 1 and len(b.code) > 2:
        text = b.text(1, len(b.code) - 2)
        b = Body(text)
    return text


def rw_steps(src, rng):
    """v = a & b; against v = a; v &= b;: a calculation in steps in one built-in local"""
    body = Body(src)
    sts = statements(body)
    types = {}
    for s0, s1, _ in sts:
        d = simple_decl(body, s0, s1)
        if d and body.t(d[0]) != '*' and body.t(s0) != 'const':
            types[d[1]] = d
    cands = []
    for i, (s0, s1, _) in enumerate(sts):
        if body.t(s0 - 1) not in STARTS:
            continue
        d = simple_decl(body, s0, s1)
        if d and types.get(d[1]) == d and d[2] is not None:
            name, eq = d[1], d[2]
        elif body.t(s0) in types and body.t(s0 + 1) == '=':
            name, eq = body.t(s0), s0 + 1
        else:
            continue
        inner = Body(body.text(eq + 1, s1 - 1))
        last, top, depth = len(inner.code) - 1, [], 0
        binary = set(inner.binary_ops())
        for j in range(last + 1):
            depth += (inner.t(j) in OPEN) - (inner.t(j) in CLOSE)
            if depth == 0 and (j in binary or inner.t(j) in ('?', ',')):
                top.append(j)
        if top and all(inner.t(j) in STEP_OPS for j in top):
            low = min(PREC[inner.t(j)] for j in top)
            j = max(j for j in top if PREC[inner.t(j)] == low)      # the one done last
            op = inner.t(j)
            sides = [(inner.text(0, j - 1), inner.text(j + 1, last))]
            if op in COMMUTATIVE:
                sides.append(sides[0][::-1])
            ind = indent_at(src, body.span(s0, s0)[0])
            for a, b in sides:
                if unwrap(a) == name or used_at(Body(b), name, 0, len(Body(b).code) - 1):
                    continue        # rw_compound has the first; in the second b would read the first step
                cands.append((body.span(eq + 1, s1), f'{unwrap(a)};\n{ind or " "}{name} {op}= {unwrap(b)};'))
        # the other way
        if i + 1 < len(sts):
            n0, n1, _ = sts[i + 1]
            op = body.t(n0 + 1)
            if n0 == s1 + 1 and body.t(n0) == name and op in ASSIGN and op[:-1] in STEP_OPS and \
                    not used_at(body, name, n0 + 2, n1 - 1):
                a, b = body.text(eq + 1, s1 - 1), body.text(n0 + 2, n1 - 1)
                cands.append(((body.span(eq + 1, eq + 1)[0], body.span(n1, n1)[1]),
                              f'{wrap(a)} {op[:-1]} {wrap(b)};'))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


def rw_call_parens(src, rng):
    """f(a * b, c + d) against f((a * b), (c + d)): brackets round every argument at once, as a
    macro leaves them; one alone often changes nothing"""
    body = Body(src)
    cands = []
    for j in range(1, len(body.code)):
        if body.t(j) != '(' or body.k(j - 1) != 'id' or body.t(j - 1) in KEYWORDS | TYPES:
            continue
        m = body.match(j)
        start = body.operand_left(j - 1)
        if m is None or start is None or body.k(start - 1) == 'id' and body.t(start - 1) not in KEYWORDS \
                or body.t(start - 1) in ('*', '&') and body.is_declarator(start - 1):
            continue        # a declaration
        p = call_parts(body, start, m)
        if not p:
            continue
        opened, closed = [], []
        for x, y in p[2]:
            if body.t(x) == '(' and body.match(x) == y:
                opened.append((x, y))
            elif y > x:
                closed.append((x, y))
        if closed:
            cands.append([(body.span(x, y), f'({body.text(x, y)})') for x, y in closed])
        if opened:
            cands.append([(body.span(x, y), body.text(x + 1, y - 1)) for x, y in opened if y > x + 1])
    cands = [c for c in cands if c]
    if not cands:
        return None
    for (s, e), new in sorted(rng.choice(cands), reverse=True):
        src = src[:s] + new + src[e:]
    return src


def rw_reread(src, rng):
    """n = count; ... n ... against n = count; ... count ...: one use of a local copy reads the
    global or member itself, and the other way round"""
    body = Body(src)
    cands = []
    for s0, s1, _ in statements(body):
        d = simple_decl(body, s0, s1)
        if not d or d[2] is None or body.t(s0 - 1) not in STARTS:
            continue
        name, a, b = d[1], d[2] + 1, s1 - 1
        if body.k(a) != 'id' or body.t(a) in KEYWORDS or body.operand_right(a) != b or \
                has_effects(body, a, b, calls=True):
            continue            # only a variable, a member or an element
        init = body.text(a, b)
        ids = {body.t(x) for x in range(a, b + 1) if body.k(x) == 'id'}
        end = block_end(body, s1 + 1)
        for x in range(s1 + 1, end):
            if any(modified(body, n, s1 + 1, x) for n in ids | {name}):
                break
            if body.t(x - 1) in ('.', '->', '::', '&') and not body.is_operand_end(x - 2) or \
                    body.t(x - 1) in ('.', '->', '::'):
                continue
            if body.t(x) == name:
                cands.append((body.span(x, x), init))
            elif body.t(x) == body.t(a) and x + b - a < end and body.text(x, x + b - a) == init and \
                    body.t(x + b - a + 1) not in ('(', '[', '.', '->', '::'):
                cands.append((body.span(x, x + b - a), name))
    if not cands:
        return None
    (s, e), new = rng.choice(cands)
    return src[:s] + new + src[e:]


LIMIT_NAMES = ('end', 'limit', 'end2', 'limit2')


def rw_loop_limit(src, rng):
    """for (int i = a; i < a + n; i++) against int end = a + n; for (...; i < end; ...), in every
    later for of the block with the same limit"""
    body = Body(src)
    names = {body.t(x) for x in range(len(body.code)) if body.k(x) == 'id'}
    fresh = next((n for n in LIMIT_NAMES if n not in names), None)
    ints = set()
    for x in range(len(body.code)):
        if body.t(x) == 'int' and body.t(x - 1) != 'unsigned' and body.k(x + 1) == 'id':
            ints.add(body.t(x + 1))
    loops = []
    for j in range(len(body.code)):
        if body.t(j) != 'for' or body.t(j + 1) != '(':
            continue
        m = body.match(j + 1)
        semis = top_level(body, j + 2, m - 1, ';') if m else []
        if len(semis) != 2 or semis[1] - semis[0] < 4:
            continue
        c = semis[0] + 1
        if body.t(c) in ints and body.t(c + 1) in FLIP and semis[1] - 1 > c + 2:
            a, b = c + 2, semis[1] - 1
            if not has_effects(body, a, b, calls=True) and not used_at(body, body.t(c), a, b) and \
                    not any(body.t(x) in ('&&', '||', '?', ',') or body.t(x) in FLIP for x in range(a, b + 1)):
                loops.append((j, m, a, b))
    cands = []
    for i, (j, m, a, b) in enumerate(loops):
        if not fresh or body.t(j - 1) not in STARTS:
            continue
        text, end = body.text(a, b), block_end(body, j)
        ids = {body.t(x) for x in range(a, b + 1) if body.k(x) == 'id'}
        if any(modified(body, n, j, end - 1) for n in ids):
            continue
        same = [(p, q) for k, _, p, q in loops[i:] if k < end and body.text(p, q) == text]
        cands.append((j, [body.span(p, q) for p, q in same], text))
    if not cands:
        return None
    j, spans, text = rng.choice(cands)
    at = body.span(j, j)[0]
    for s, e in sorted(spans, reverse=True):
        src = src[:s] + fresh + src[e:]
    return src[:at] + f'int {fresh} = {text};\n{indent_at(src, at) or " "}' + src[at:]


def rw_move_statement(src, rng):
    """a statement moved two or more places up or down in its block, past simple statements, loops
    and ifs: rw_swap_statements only swaps neighbours, and a step between can score worse"""
    body = Body(src)
    sts = [x for x in statements(body) if body.t(x[0]) not in ('return', 'break', 'continue', 'goto')
           and body.t(x[0] - 1) in STARTS]
    cands = []
    for s0, s1, _ in sts:
        here = body.line_span(s0, s1)
        if not here or not here[0]:
            continue
        top, end = block_start(body, s0), block_end(body, s1 + 1)
        declared = body.declared(s0, s1)
        ids = {body.t(x) for x in range(s0, s1 + 1) if body.k(x) == 'id'}
        # the places before the other statements of this very block
        places = [x for x, y, _ in sts if x != s0 and body.line_span(x, y) and block_start(body, x) == top and block_end(body, x) == end]
        up = [x for x in places if x < s0]
        down = [x for x in places if x > s1]
        for x in up[:-1]:
            # not above the declaration of something it uses
            if not any(body.declared(a, b) & ids for a, b, _ in sts if x <= a < s0):
                cands.append((here, next(body.line_span(a, b) for a, b, _ in sts if a == x), 0))
        # below the statement before each of those, and below the last one
        for x, y in [(x, y) for x, y, _ in sts if x in down[1:]]:
            # a declaration not below a use of its name
            if not any(used_at(body, n, s1 + 1, y) for n in declared):
                cands.append((here, body.line_span(x, y), 1))
    if not cands:
        return None
    (s, e), at, below = rng.choice(cands)
    line = src[s:e]
    if not below:
        return src[:at[0]] + line + '\n' + src[at[0]:s - 1] + src[e:]
    return src[:s] + src[e + 1:at[1]] + '\n' + line + src[at[1]:]


REWRITES = [(rw_swap_statements, 3), (rw_commute, 3), (rw_flip, 1), (rw_add_parens, 3),
            (rw_drop_parens, 2), (rw_compound, 1), (rw_swap_if_else, 1), (rw_incdec, 1), (rw_negate, 2),
            (rw_split_and, 1), (rw_bool_cond, 1), (rw_block, 1), (rw_split_decl, 1),
            (rw_ternary_swap, 1), (rw_ternary_if, 1), (rw_ternary_call, 1), (rw_early_return, 1),
            (rw_temp, 2), (rw_copy_init, 1), (rw_sign, 1), (rw_zero_test, 1), (rw_for_step, 1),
            (rw_float_suffix, 1), (rw_move_decl, 1), (rw_steps, 1), (rw_call_parens, 1),
            (rw_reread, 1), (rw_loop_limit, 1), (rw_move_statement, 2)]


def mutate(src, rng, depth=3):
    for _ in range(rng.randint(1, depth)):
        for _ in range(10):
            fn = rng.choices([f for f, _ in REWRITES], [w for _, w in REWRITES])[0]
            try:
                new = fn(src, rng)
            except (IndexError, TypeError, ValueError):
                new = None  # code the simple parser does not follow: try another rewrite
            if new is not None and new != src:
                src = new
                break
    return src


# ---------------------------------------------------------------------------------------------
# Scoring


SENTINEL = 0x00500000  # inside IMAGE: a relocated field reads as an address, as in the exe


def normalize(code, base, size, masked=()):
    """Instruction lines with addresses masked and local branches as instruction counts.

    In an object a relocated field holds an addend, not an address, so it is overwritten
    with SENTINEL first; after that both sides mask every value that lies in the image."""
    code = bytearray(code[:size])
    for off in sorted(masked):
        if off + 4 <= size and all(o in masked for o in range(off, off + 4)) \
                and (off - 1) not in masked:
            code[off:off + 4] = SENTINEL.to_bytes(4, 'little')  # a call's target then lies outside
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    in_image = lambda v: IMAGE[0] <= v < IMAGE[1]
    insns = []
    for ins in md.disasm_lite(bytes(code), base):
        if ins[2] in ('nop', 'int3') and all(b in PAD for b in code[ins[0] - base:]):
            break
        insns.append(ins)
    index = {addr: i for i, (addr, _, _, _) in enumerate(insns)}
    out = []
    for i, (addr, isz, mnem, ops) in enumerate(insns):
        if (mnem == 'call' or mnem.startswith(('j', 'loop'))) and re.fullmatch(r'0x[0-9a-f]+', ops):
            t = int(ops, 16)
            if mnem != 'call' and t in index:  # a call to itself is still a call
                # by instructions jumped, so code added elsewhere does not move every branch
                ops = f'{index[t] - i:+d} insns'
            elif mnem != 'call' and base <= t < base + size:
                ops = f'start+{t - base:#x}'
            else:
                ops = '<reloc>'
        else:
            ops = re.sub(r'0x[0-9a-f]+', lambda m: '<reloc>' if in_image(int(m.group(), 16)) else m.group(), ops)
        # __except_list is an absolute symbol at 0: the linker turns fs:[reloc] into fs:[0]
        out.append(f'{mnem} {ops}'.replace('fs:[<reloc>]', 'fs:[0]'))
    return out


def diff_lines(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    same = sum(bl.size for bl in sm.get_matching_blocks())
    return len(a) + len(b) - 2 * same


class Target:
    def __init__(self, addr):
        self.addr = addr
        sizes = {}
        for line in (ROOT / 'data' / 'functions.csv').read_text().splitlines():
            m = re.match(r'([0-9a-f]{8})\|(\d+)\|', line)
            if m:
                sizes[int(m.group(1), 16)] = int(m.group(2))
        if addr not in sizes:
            sys.exit(f'0x{addr:08x} is not a function in data/functions.csv')
        self.size = sizes[addr]
        pe = PE(str(ROOT / 'orig' / 'GrachtenRacer.exe'))
        code = pe.bytes(addr, self.size)
        self.lines = normalize(code, addr, self.size)

    def score_obj(self, obj_path, symbol):
        """(differing lines, symbol) of the best function in the object whose name contains symbol."""
        best = None
        for name, code, masked in COFF(obj_path).functions():
            if symbol not in name:
                continue
            lines = normalize(code, 0, len(code), masked)
            d = diff_lines(self.lines, lines)
            if best is None or d < best[0]:
                best = (d, name)
        return best


# ---------------------------------------------------------------------------------------------
# Compiling


def macro_defines(body, expanded, head, dirs):
    """(['#define ...\n'], '') for the macros BODY uses, from what the preprocessor made of it
    (EXPANDED) or else from the first definition in HEAD or the headers under DIRS; (None, why)"""
    code = lambda text: [(k, t) for k, t, _ in tokenize(text) if k not in ('ws', 'comment')]
    a, b = code(body), code(expanded)
    names = sorted({t for k, t in a if k == 'id'} - {t for k, t in b if k == 'id'})
    if not names:
        return [], ''
    out = []
    sm = difflib.SequenceMatcher(None, [t for _, t in a], [t for _, t in b], autojunk=False)
    from_body = {}
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == 'replace' and i2 - i1 == 1 and a[i1][1] in names and (i2 >= len(a) or a[i2][1] != '('):
            from_body.setdefault(a[i1][1], ' '.join(t for _, t in b[j1:j2]))
    headers = None
    for name in names:
        if name in from_body:
            out.append(f'#define {name} {from_body[name]}\n')
            continue
        call = any(t == name and i + 1 < len(a) and a[i + 1][1] == '(' for i, (_, t) in enumerate(a))
        pat = re.compile(r'^[ \t]*#[ \t]*define[ \t]+' + re.escape(name) + (r'\(' if call else r'(?![\w(])')
                         + r'.*(?:\\\n.*)*', re.M)
        m = pat.search(head)
        if not m:
            if headers is None:
                headers = []
                for d in dirs:
                    for f in sorted(Path(d).rglob('*')):
                        if f.suffix.lower() in ('.h', '.hpp', '.inl') and f.is_file():
                            headers.append(f)
            for f in headers:
                m = pat.search(f.read_text(encoding=ENCODING, errors='replace'))
                if m:
                    break
        if not m:
            return None, f'no definition found for the macro {name}'
        out.append(m.group().strip() + '\n')
    return out, ''


class Compiler:
    """Compiles the file with a candidate body, in one of `jobs` slots.

    The headers are most of a compile (about 1.2 s of 1.4 under Wine), so prepare() runs the
    preprocessor once on the file with markers around the body; a candidate is then that output
    with its body pasted in, after the #defines of the macros the body uses (about 0.25 s).
    prepare() keeps this only when it gives the original body exactly the code the whole file
    gives it."""

    MARK = '__permute_body_here__'

    def __init__(self, path, jobs):
        self.path = path
        rel = path.relative_to(SRC)
        self.flags = build.ENGINE_CFLAGS if rel.parts[0] == 'engine' else build.CFLAGS
        build.BUILD.mkdir(exist_ok=True)
        build.stl_long_names()
        self.tmp = Path(tempfile.mkdtemp(prefix='permute-', dir=build.BUILD))
        self.slots = []
        for i in range(jobs):
            d = self.tmp / f'w{i}'
            d.mkdir()
            self.slots.append(d)
        self.free = list(self.slots)
        self.lock = threading.Lock()
        self.head = self.tail = ''
        self.pre = None                 # (before, after) the body in the preprocessed file
        self.env = {}                   # slot -> environment with its own Wine prefix
        self.keepers = []

    def own_prefixes(self):
        """give each slot its own Wine prefix, so its own wineserver: one wineserver serves every
        Wine process of a prefix, one at a time, and with several compiles it was the bottleneck
        (58% of a core for four on the grind machine). The copies are hard links but for the
        registry, which Wine rewrites; a Wine process kept open in each keeps its wineserver up.
        False when there is no prefix to copy yet."""
        src = Path(os.environ.get('WINEPREFIX') or Path.home() / '.local/share/grachten-racer-re/wineprefix')
        if not (src / 'system.reg').is_file():
            return False
        for i, d in enumerate(self.slots):
            dst = self.tmp / f'wine{i}'
            shutil.copytree(src, dst, symlinks=True, copy_function=os.link)
            for f in dst.glob('*.reg'):
                f.unlink()
                shutil.copy2(src / f.name, f)
            env = dict(os.environ, WINEPREFIX=str(dst), WINEDEBUG='-all', WINEARCH='win32')
            self.env[d] = env
            self.keepers.append(subprocess.Popen(['wine', 'cmd.exe'], env=env, stdin=subprocess.PIPE,
                                                 stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
        return True

    def cl(self, d, cpp, args):
        # The file's own folder first, so its "..." includes resolve as in the build.
        return [str(build.MSVC), 'CL', *args, *self.flags, '/I' + build.winpath(self.path.parent),
                '/I' + build.winpath(SRC), '/I' + build.winpath(build.BUILD / 'include'),
                '/Fd' + build.winpath(d / 'vc.pdb'), build.winpath(cpp)]

    def prepare(self, head, body, tail, code_of):
        """Use the preprocessed file from now on if the original body compiles to the same code
        (CODE_OF an object) in it as in the whole file; (on, why)"""
        self.head, self.tail = head, tail
        d = self.tmp / 'pre'
        d.mkdir()
        cpp = d / self.path.name
        cpp.write_text(head + self.MARK + body + self.MARK + tail, encoding=ENCODING)
        code, out, _ = self.run(self.cl(d, cpp, ['/E']), d / 'pre.i')
        parts = out.split(self.MARK)
        if code or len(parts) != 3:
            return False, 'the preprocessor failed'
        before, expanded, after = parts
        # the preprocessor took the #defines away: put back the ones the body uses
        defines, why = macro_defines(body, expanded, head, self.include_dirs())
        if defines is None:
            return False, why
        before = before.rstrip(' ') + '\n' + ''.join(defines) if defines else before
        codes = []
        for pre in (None, (before, after)):
            self.pre = pre
            d, obj, _ = self.compile(body)
            try:
                codes.append(code_of(obj) if obj else None)
            finally:
                self.release(d)
        if codes[1] is None:
            why = 'the original body does not compile in the preprocessed file'
        elif codes[0] != codes[1]:
            why = 'the preprocessed file gives the function other code'
        else:
            return True, ', '.join(x.split()[1].split('(')[0] for x in defines)
        self.pre = None
        return False, why

    def include_dirs(self):
        t = build.TOOLCHAIN
        return [self.path.parent, SRC, build.BUILD / 'include', t / 'VC98' / 'INCLUDE', t / 'VC98' / 'MFC' / 'INCLUDE']

    def compile(self, body, fast=True):
        """(slot, path of the object or None if it did not compile, log). The caller must release() the slot."""
        with self.lock:
            d = self.free.pop()
        cpp = d / self.path.name
        obj = d / (self.path.stem + '.obj')
        if fast and self.pre:
            cpp.write_text(self.pre[0] + body + self.pre[1], encoding=ENCODING)
        else:
            cpp.write_text(self.head + body + self.tail, encoding=ENCODING)
        if obj.exists():
            obj.unlink()
        code, out, err = self.run(self.cl(d, cpp, ['/c', '/Fo' + build.winpath(obj)]), d / 'cl.log', self.env.get(d))
        return d, (obj if code == 0 and obj.exists() else None), out + err

    @staticmethod
    def run(cmd, out, env=None):
        """(exit code, standard output, error output) of CMD, through files OUT and OUT.err: Wine's
        helper processes inherit a pipe and hold it open until Wine shuts down, 1.6 s a compile"""
        with open(out, 'w+b') as f, open(str(out) + '.err', 'w+b') as e:
            code = subprocess.run(cmd, stdin=subprocess.DEVNULL, stdout=f, stderr=e, env=env).returncode
            f.seek(0)
            e.seek(0)
            return code, f.read().decode(ENCODING), e.read().decode(ENCODING, 'replace')

    def release(self, d):
        with self.lock:
            self.free.append(d)

    def cleanup(self):
        for k in self.keepers:
            try:
                k.communicate(b'exit\r\n', timeout=10)
            except (subprocess.TimeoutExpired, OSError, ValueError):
                k.kill()
        shutil.rmtree(self.tmp, ignore_errors=True)


# ---------------------------------------------------------------------------------------------


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('addr', type=lambda s: int(s, 16))
    ap.add_argument('--minutes', type=float, default=10)
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 1)
    ap.add_argument('--seed', type=int)
    ap.add_argument('--symbol', help='substring of the decorated name (default: the function name)')
    ap.add_argument('--keep-failed', action='store_true', help='save the first candidates that do not compile')
    ap.add_argument('--no-cleanup', action='store_true', help='keep the best version as found, unneeded changes and all')
    ap.add_argument('--shared-wine', action='store_true', help='compile every job in the one Wine prefix')
    ap.add_argument('--slow', action='store_true', help='compile the whole file for each try, not the preprocessed one')
    ap.add_argument('--score', action='store_true', help='print the differing lines of the source as it is, and stop')
    a = ap.parse_args()

    path, text, b0, b1, name, auto_symbol = find_function(a.addr)
    head, body0, tail = text[:b0], text[b0:b1], text[b1:]
    target = Target(a.addr)
    symbol = a.symbol or auto_symbol
    out = ROOT / 'build' / 'permute' / f'{a.addr:08x}'
    out.mkdir(parents=True, exist_ok=True)
    rel = path.relative_to(ROOT)
    print(f'0x{a.addr:08x} {name} in {rel}, {target.size} bytes, {len(target.lines)} instructions')

    comp = Compiler(path, a.jobs)
    # a stopped run (SIGTERM) still removes its temporary folder
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    try:
        comp.head, comp.tail = head, tail
        d, obj, log = comp.compile(body0, fast=False)
        try:
            if obj is None:
                sys.exit(f'{rel} does not compile as it is:\n{log}')
            base = target.score_obj(obj, symbol)
        finally:
            comp.release(d)
        if base is None:
            sys.exit(f'no function whose name contains {symbol!r} in the object: pass --symbol')
        best_score, sym = base
        print(f'start: {best_score} differing lines ({sym})')
        if a.score:
            return
        if best_score == 0:
            print('already 0 differing lines: nothing to do (check tools/reccmp.sh for names and data)')
            return

        def code_of(obj):
            return [(bytes(c), sorted(m)) for n, c, m in COFF(obj).functions() if n == sym]

        if not a.shared_wine and comp.own_prefixes():
            print(f'a Wine prefix for each of the {a.jobs} jobs')
        if a.slow:
            print('compiling the whole file for each try (--slow)')
        else:
            t0 = time.time()
            on, why = comp.prepare(head, body0, tail, code_of)
            print(f'compiling the preprocessed file for each try (checked in {time.time() - t0:.1f} s'
                  + (f'; macros put back: {why})' if why else ')') if on
                  else f'compiling the whole file for each try: {why}', flush=True)
        search(a, comp, target, sym, body0, best_score, head, tail, rel, out)
    finally:
        comp.cleanup()


POOL = 64           # the best versions found, where a stuck search starts again
TEMPERATURE = 0.5   # a try n lines worse than the current version becomes it with chance exp(-n / T)


CLEANUP_SECONDS = 60    # grind stops a job two minutes after its hours


def changes(base, new):
    """the parts where NEW's lines differ from BASE's, one line apiece where lines were replaced
    one for one: [(i1, i2, j1, j2)] into base's and new's lines"""
    a, b = base.splitlines(True), new.splitlines(True)
    out = []
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if op == 'equal':
            continue
        if op == 'replace' and i2 - i1 == j2 - j1:
            out += [(i1 + k, i1 + k + 1, j1 + k, j1 + k + 1) for k in range(i2 - i1)]
        else:
            out.append((i1, i2, j1, j2))
    return a, b, out


def undo(a, b, parts, undone):
    """NEW with the parts in UNDONE put back as they are in BASE"""
    text, j = [], 0
    for k, (i1, i2, j1, j2) in enumerate(parts):
        text += b[j:j1]
        text += a[i1:i2] if k in undone else b[j1:j2]
        j = j2
    return ''.join(text + b[j:])


def cleanup(a, comp, target, sym, body0, best, best_score):
    """BEST with every change the score does not need taken back, or None when none can be; the
    search wanders, so a winner also carries changes that do nothing"""
    base_lines, new_lines, parts = changes(body0, best)
    deadline = time.time() + CLEANUP_SECONDS
    scores = {}

    def score(undone):
        key = frozenset(undone)
        if key not in scores:
            d, obj, _ = comp.compile(undo(base_lines, new_lines, parts, key))
            try:
                res = target.score_obj(obj, sym) if obj else None
            finally:
                comp.release(d)
            scores[key] = res[0] if res else None
        return scores[key]

    def keeps(x):
        return x is not None and x <= best_score

    undone = set()
    with ThreadPoolExecutor(max_workers=a.jobs) as pool_x:
        while time.time() < deadline:
            rest = [k for k in range(len(parts)) if k not in undone]
            tries = list(pool_x.map(lambda k: (k, score(undone | {k})), rest))
            ok = [k for k, x in tries if keeps(x)]
            if not ok:
                break
            if len(ok) > 1 and keeps(score(undone | set(ok))):
                undone |= set(ok)
            else:
                undone.add(ok[0])
    clean = undo(base_lines, new_lines, parts, undone)
    # then single rewrites that bring it closer to the original (taking a !(!x) or a { } away, say)
    toks = lambda t: [x for k, x, _ in tokenize(t) if k not in ('ws', 'comment')]
    goal = toks(body0)
    dist = lambda t: diff_lines(goal, toks(t))
    rng = random.Random(0)
    tested = set()
    with ThreadPoolExecutor(max_workers=a.jobs) as pool_x:
        while time.time() < deadline:
            now = dist(clean)
            closer = {}
            for _ in range(300):
                new = mutate(clean, rng, 1)
                if new not in tested and new not in closer and dist(new) < now:
                    closer[new] = dist(new)
            if not closer:
                break
            tested.update(closer)
            ranked = sorted(closer, key=closer.get)[:4 * a.jobs]

            def try_one(t):
                d, obj, _ = comp.compile(t)
                try:
                    res = target.score_obj(obj, sym) if obj else None
                finally:
                    comp.release(d)
                return t, res[0] if res else None

            ok = [t for t, x in pool_x.map(try_one, ranked) if keeps(x)]
            if not ok:
                break
            clean = min(ok, key=closer.get)
    if clean == best:
        return None
    if comp.pre:            # confirmed in the whole file, as a new best is
        d, obj, _ = comp.compile(clean, fast=False)
        try:
            res = target.score_obj(obj, sym) if obj else None
        finally:
            comp.release(d)
        if not res or res[0] > best_score:
            return None
    print(f'cleanup: {diff_lines(base_lines, new_lines)} changed lines down to '
          f'{diff_lines(base_lines, clean.splitlines(True))}', flush=True)
    return clean


def search(a, comp, target, sym, body0, best_score, head, tail, rel, out):
    rng = random.Random(a.seed)
    best, current, cur_score = body0, body0, best_score
    pool = {body0: best_score}
    seen = {hashlib.sha1(body0.encode()).digest()}
    tried = failed = 0
    depth = 3           # the most rewrites stacked in one try; grows while the search is stuck
    deadline = time.time() + a.minutes * 60
    next_status = 0
    lock = threading.Lock()

    def from_pool():
        """one of the best versions found, the better ones more often"""
        ranked = sorted(pool.items(), key=lambda kv: kv[1])
        text, score = rng.choices(ranked, [1 / (i + 1) for i in range(len(ranked))])[0]
        return text, score

    def candidate():
        nonlocal current, cur_score, depth
        with lock:
            for attempt in range(1, 401):
                new = mutate(current, rng, depth)
                h = hashlib.sha1(new.encode()).digest()
                if h not in seen:
                    seen.add(h)
                    return new
                if attempt % 50 == 0:
                    # everything near here has been tried: go deeper, from another good version
                    depth = min(depth + 1, 8)
                    current, cur_score = from_pool()
        return None

    def run(new, best_then):
        d, obj, log = comp.compile(new)
        try:
            if obj is None and a.keep_failed and failed < 20:
                patch = ''.join(difflib.unified_diff(body0.splitlines(True), new.splitlines(True)))
                (out / f'failed-{tried:05d}.txt').write_text(patch + '\n' + log, encoding=ENCODING, errors='replace')
            res = target.score_obj(obj, sym) if obj else None
        finally:
            comp.release(d)
        if res and res[0] < best_then and comp.pre:
            # a new best is confirmed in the whole file before it is reported
            d, obj, log = comp.compile(new, fast=False)
            try:
                res = target.score_obj(obj, sym) if obj else None
            finally:
                comp.release(d)
        return new, res

    with ThreadPoolExecutor(max_workers=a.jobs) as pool_x:
        running = set()
        while time.time() < deadline and best_score > 0:
            while len(running) < a.jobs:
                new = candidate()
                if new is None:
                    break
                running.add(pool_x.submit(run, new, best_score))
            if not running:
                print('no more rewrites to try')
                break
            done, running = wait(running, timeout=5, return_when=FIRST_COMPLETED)
            if time.time() >= next_status:
                # decomp-permuter's status line: grind's web page counts iterations from it
                print(f'iteration {tried}, {failed} errors, score = {best_score}', flush=True)
                next_status = time.time() + 10
            for f in done:
                new, res = f.result()
                tried += 1
                if res is None:
                    failed += 1
                    continue
                score = res[0]
                with lock:
                    pool[new] = score
                    if len(pool) > POOL:
                        del pool[max(pool, key=pool.get)]
                    if score < best_score:
                        best_score, best = score, new
                        current, cur_score = new, score
                        n = len(list(out.glob('*.cpp')))
                        (out / f'{n:03d}-{score}.cpp').write_text(head + new + tail, encoding=ENCODING)
                        patch = ''.join(difflib.unified_diff(
                            body0.splitlines(True), new.splitlines(True), f'a/{rel}', f'b/{rel}'))
                        (out / f'{n:03d}-{score}.diff').write_text(patch, encoding=ENCODING)
                        print(f'\n== {score} differing lines after {tried} tries '
                              f'({out.relative_to(ROOT)}/{n:03d}-{score}.diff)\n{patch}', flush=True)
                    elif score <= cur_score:
                        if rng.random() < 0.5:
                            current, cur_score = new, score     # wander among versions as good
                    elif rng.random() < math.exp(-(score - cur_score) / TEMPERATURE):
                        current, cur_score = new, score         # a step back, for a change that takes two
                    if rng.random() < 0.02:
                        current, cur_score = from_pool()
        for f in running:
            f.cancel()
    if best != body0 and not a.no_cleanup:
        clean = cleanup(a, comp, target, sym, body0, best, best_score)
        if clean is not None:
            n = len(list(out.glob('*.cpp')))
            (out / f'{n:03d}-{best_score}.cpp').write_text(head + clean + tail, encoding=ENCODING)
            patch = ''.join(difflib.unified_diff(
                body0.splitlines(True), clean.splitlines(True), f'a/{rel}', f'b/{rel}'))
            (out / f'{n:03d}-{best_score}.diff').write_text(patch, encoding=ENCODING)
            print(f'\n== {best_score} differing lines, cleaned up: only the changes the score needs '
                  f'({out.relative_to(ROOT)}/{n:03d}-{best_score}.diff)\n{patch}', flush=True)
    print(f'\ndone: {tried} tried ({failed} did not compile), best {best_score} differing lines'
          + (f'; files in {out.relative_to(ROOT)}' if best != body0 else ''))
    if best_score == 0:
        print('0 differing lines: copy the change into src/ and confirm with tools/reccmp.sh --verbose '
              f'0x{a.addr:08x}')


if __name__ == '__main__':
    main()
