"""Try small rewrites of one function's source and keep those that bring it closer to the original.

Usage: python3 -I tools/permute.py ADDR [--minutes N] [--jobs N] [--seed N] [--symbol TEXT] [--score]

ADDR is the address in a `// FUNCTION:` (or STUB, TEMPLATE, LIBRARY) annotation in src/.
The permuter changes only that function's body, with the rewrites that docs/COMPILER.md
keeps finding: the order of two statements, parentheses around a sub-expression, the
operand order of + * == != & | ^, a < b against b > a, `x += y` against `x = x + y`, and
`if (c) {A} else {B}` against `if (!(c)) {B} else {A}`.

Each candidate compiles the whole .cpp with the build's flags (so /Ob2 inlines the same
functions as in the build) and is scored against the original: the number of instruction
lines that differ, with relocated operands masked and branches inside the function compared
by the number of instructions they jump. Calls are compared as "call <reloc>", so a wrong callee does not show here; check
the result with tools/reccmp.sh.

A better candidate is written to build/permute/<addr>/ as the whole file plus a diff of the
body, and printed. Nothing in src/ changes. The rewrites keep the code valid C++, but not
always the same meaning (two statements that depend on each other can swap): read every
suggestion, keep only what a 2000 developer could have written, and confirm with
tools/check.sh. Zero differing lines means the normalized instruction sequences agree.
Check call targets, relocated data and behavior, then confirm the linked result with
tools/reccmp.sh and tools/check.sh.

Stops after --minutes (default 10), or at 0 differing lines. --jobs sets the parallel
compiles (default: the number of CPUs). --score only scores the source as it is. --symbol picks the function in the object when its
name is ambiguous (a substring of the decorated name).
"""
import argparse, difflib, hashlib, os, random, re, shutil, signal, subprocess, sys, tempfile, time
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
        self.code = [i for i, (k, _, _) in enumerate(self.items) if k not in ('ws', 'comment')]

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


REWRITES = [(rw_swap_statements, 3), (rw_commute, 3), (rw_flip, 1), (rw_add_parens, 3),
            (rw_drop_parens, 2), (rw_compound, 1), (rw_swap_if_else, 1)]


def mutate(src, rng):
    for _ in range(rng.randint(1, 3)):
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


class Compiler:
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

    def compile(self, text):
        """Path of the object, or None if it did not compile. The caller must release() the slot."""
        with self.lock:
            d = self.free.pop()
        cpp = d / self.path.name
        obj = d / (self.path.stem + '.obj')
        cpp.write_text(text, encoding=ENCODING)
        if obj.exists():
            obj.unlink()
        # The file's own folder first, so its "..." includes resolve as in the build.
        cmd = [str(build.MSVC), 'CL', '/c', *self.flags, '/I' + build.winpath(self.path.parent),
               '/I' + build.winpath(SRC), '/I' + build.winpath(build.BUILD / 'include'),
               '/Fd' + build.winpath(d / 'vc.pdb'), '/Fo' + build.winpath(obj), build.winpath(cpp)]
        r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
        return d, (obj if r.returncode == 0 and obj.exists() else None), r.stdout + r.stderr

    def release(self, d):
        with self.lock:
            self.free.append(d)

    def cleanup(self):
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
        d, obj, log = comp.compile(text)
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
        rng = random.Random(a.seed)
        best, current = body0, body0
        seen = {hashlib.sha1(body0.encode()).digest()}
        tried = failed = 0
        deadline = time.time() + a.minutes * 60
        next_status = 0
        lock = threading.Lock()

        def candidate():
            for _ in range(50):
                with lock:
                    new = mutate(current, rng)
                    h = hashlib.sha1(new.encode()).digest()
                    if h not in seen:
                        seen.add(h)
                        return new
            return None

        def run(new):
            d, obj, log = comp.compile(head + new + tail)
            try:
                if obj is None and a.keep_failed and failed < 20:
                    patch = ''.join(difflib.unified_diff(body0.splitlines(True), new.splitlines(True)))
                    (out / f'failed-{tried:05d}.txt').write_text(patch + '\n' + log, encoding=ENCODING, errors='replace')
                return new, (target.score_obj(obj, sym) if obj else None)
            finally:
                comp.release(d)

        with ThreadPoolExecutor(max_workers=a.jobs) as pool:
            running = set()
            while time.time() < deadline and best_score > 0:
                while len(running) < a.jobs:
                    new = candidate()
                    if new is None:
                        break
                    running.add(pool.submit(run, new))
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
                        if score < best_score:
                            best_score, best, current = score, new, new
                            n = len(list(out.glob('*.cpp')))
                            (out / f'{n:03d}-{score}.cpp').write_text(head + new + tail, encoding=ENCODING)
                            patch = ''.join(difflib.unified_diff(
                                body0.splitlines(True), new.splitlines(True), f'a/{rel}', f'b/{rel}'))
                            (out / f'{n:03d}-{score}.diff').write_text(patch, encoding=ENCODING)
                            print(f'\n== {score} differing lines after {tried} tries '
                                  f'({out.relative_to(ROOT)}/{n:03d}-{score}.diff)\n{patch}', flush=True)
                        elif score == best_score and rng.random() < 0.3:
                            current = new  # wander among equally good versions
                        elif rng.random() < 0.05:
                            current = best
            for f in running:
                f.cancel()
        print(f'\ndone: {tried} tried ({failed} did not compile), best {best_score} differing lines'
              + (f'; files in {out.relative_to(ROOT)}' if best != body0 else ''))
        if best_score == 0:
            print('0 differing lines: copy the change into src/ and confirm with tools/reccmp.sh --verbose '
                  f'0x{a.addr:08x}')
    finally:
        comp.cleanup()


if __name__ == '__main__':
    main()
