# VC6 SP4 Matching Cheatsheet (Compact)

> Compact edition of [docs/COMPILER.md](COMPILER.md) (~1k tokens) for small/local models.
> Build flags: `cl /c /O2 /Ob2 /GX /GR /MT` (VC6 Pro SP4, default `/G5`; engine omits `/D_MBCS`).
> If a specific edge case isn't here, `grep -ni <keyword> docs/COMPILER.md` — do NOT load the whole file.
> Maintainers: keep this file under ~1.5k tokens; put full case studies in `docs/COMPILER.md` and only promote recurring patterns here.

---

## 1. Hard Language & Project Rules
- **VC6 C++98 only**: no `auto`, `nullptr`, `override`, range-for, lambdas, `constexpr`, `unique_ptr`. Use `NULL`, `__int64`.
- **`for (int i = ...)` leaks `i`** into the enclosing scope in VC6; don't reuse loop variable names in two loops of one function.
- **No inline assembly** (`__asm`, `_asm`, `_emit`, `__declspec(naked)`).
- **Never trust "effective match" blindly**: verify operand order (e.g. `pow(base, exp)`), x87 stack order, and observable behavior.
- **Names:** put `// name guessed` only on a name whose meaning is in doubt. Unknown fields: `m_unk0x38`, unknown virtuals: `VTable0x14`, params: `p_foo`.

---

## 2. `fpu` Diffs (x87 Floating Point)
- **Literal vs named constant**: `x = 4.0f` emits `mov [mem], imm32`. `fld [const]; fstp [mem]` comes from `static const float kX = 4.0f;` (don't name constants shared across files if it shifts `.rdata` labels).
- **Float comparison flags** (after `fcomp; fnstsw ax`):
  - `test ah, 0x41; je` -> branch taken when `x > y` (`x <= y` falls through).
  - `test ah, 0x40` -> equality `x == y`.
  - Always read the branch by **where it jumps to**, not just the mnemonic.
- **Right-to-left term evaluation**: VC6 often evaluates `(a + b)` right to left for memory floats (e.g. `(y*y + z*z) + x*x` squares `z` first). Parentheses and operand order directly control x87 register reuse.
- **Float argument push**: `fld; push ecx; fstp [esp]` comes from an **inline getter** (`s->GetX()`); a plain member gives `mov eax, [mem]; push eax`.
- **Float reload after call**: a `float` arg used again after a call is reloaded from `[esp + N]`, whereas an `int` is kept in a callee-saved register.
- **Float reload after store**: `fld [this + off]` right after storing to the same member means the member is `volatile` (or a separate local/reference).
- **Up-front loads (`fld b; fld a; ...; fstp a; fstp b`)**: comes from plain `float` locals read again later; direct field-to-field assignment interleaves loads and stores.
- **`1.0f / length` vs `1.0 / length`**: `float length = sqrt(...); v.Scale(1.0f / length);` gives `fsqrt; fld [1.0f]; fdiv st(0), st(1)`. Without the named `float`, VC6 uses double `1.0`.
- **Float constant folding**: `x * 0.001f * 3.0f` folds into one constant; `(x * 0.001f) * 3.0f` or a local may not.
- **Clamps**: if the original stores the input before comparing it, copy it to the destination before the upper-bound test.

---

## 3. `order` & `code` Diffs (Control Flow & Register Allocation)
- **Condition & block order**:
  - `if (ok) return false; ...; return true;` vs `if (!ok) { ...; return true; } return false;` swaps the blocks.
  - Storing a condition in a named `bool` first (`bool side = ...; if (side)`) changes block order and emits `setl cl; test cl, cl; je`.
  - `index < 0 ? NULL : v[index]` puts the `NULL` case first.
- **Argument evaluation**: VC6 evaluates function arguments **right to left**, and the `this` object expression after them.
- **Post-increment timing**: `SetIndex(buf, (*p_i)++, val)` or `int i = (*p_i)++;` increments *before* the store; `buf[(*p_i)++] = val` stores first then writes back the incremented count.
- **`memset` vs field zeroing**: `memset(&m_a, 0, 8)` expands inline with a second zero register + `lea`; assigning fields one by one reuses the first zero register.
- **While loop threading**: a `while` not threaded to the loop head tested `size() != 0`, not `!empty()`.
- **Local reference to vector/container**: `T& first = m_vec[0];` or `std::vector<T>& v = m_vec;` stops VC6 from reloading the vector head or changes when an entry is read.
- **Constructor initializer list vs body**: `: m_a(1)` stores the vptr **after** member init; assignments in `{ m_a = 1; }` store the vptr **before** them.

---

## 4. `stack` Diffs (Frame Layout)
- **Named local vs temporary**: binding a return value to a named local (`MERefPtr<T> x = Load();`) moves its stack slot relative to an unnamed temporary.
- **Block scope `{ ... }`**: declaring a local inside an `if (...) { ... }` block changes its stack slot compared to early-return + outer-scope declaration.
- **Struct passed/copied via stack**: a struct copied to the stack and read field-by-field points to a **user-written copy constructor** (see `MEVector3`).

---

## 5. `names` Diffs (Symbols, Vtables, Globals, Folded Calls)
- **Vptr offset**: if all members land 4 bytes too low (`[ecx+0xc]` vs `[ecx+0x10]`), the class is missing a `virtual` method (no vptr at `+0x00`).
- **Vtable annotation**: a vtable store needs `// VTABLE: GRACHTEN 0x...` on the class. Overloads of the same virtual function name appear in the vtable in **reverse declaration order**.
- **Folded calls**: reccmp automatically accepts calls to identically-compiled folded copies (e.g. `vector<A*>::_Destroy` vs `vector<B*>::_Destroy`). If a call still differs only by name, either the callee code differs or the call target is wrong.
- **Common library addresses**:
  - `0x004d75d5` = `operator delete`, `0x004d75ac` = `operator new`
  - `0x004b747f` = `_purecall`, `0x004b85f2` = `rand`
  - `0x004d711d` = `CString::CString(LPCTSTR)`, `0x004d6e24` = `CString::CString(const CString&)`
  - `0x0051b1cc` = `_afxPchNil` (inlined default `CString` ctor)

---

## 6. STL, MFC & Engine Idioms
- **`std::vector` layout (VC6)**: size `0x10`; pointers `_First`, `_Last`, `_End` sit at `+0x04`, `+0x08`, `+0x0c` (4 bytes higher than expected!).
- **`vector::pop_back()`**: emits `erase(end() - 1)` loading `_Last` once; hand-written `erase(end() - 1)` loads it twice.
- **`list.erase(it++)` vs `it = list.erase(it)`**: compile differently; check which the original uses.
- **`it++` vs `++it` on map iterators**: `it++` costs inline budget, `++it` does not.
- **`MERelease` vs explicit `if`**: `if (m_p) { m_p->Release(); m_p = NULL; }` keeps a second `test ecx, ecx`; `MERelease(m_p)` drops it.
- **`MERefPtr::operator=`**: five engine list types (`MEControl`, `MEControlObserver`, `MEReferencable`, `MEModel`, `MEMaterial`) have specializations that call `AddRefHolder()`; plain `MERefPtr` inlines `AddRef`.
- **3D positions/velocities**: usually passed as three separate `float`s, not a struct.

---

## 7. EH Frames, Destructors & Inlining
- **EH state byte**: counts constructed objects with destructors (including inlined ones). In destructors it counts down, then starts a new count for the base class. Get member ownership right and the states fall out automatically.
- **Deleting destructor**: annotate in the header above `virtual ~Class();` with `// FUNCTION: GRACHTEN 0x...` + `// Class::`scalar deleting destructor`` (never put the by-name comment in `.cpp`).
- **Inline budget (`/Ob2`)**: VC6 expands top-level calls first, then nested calls (`push_back` -> `insert`) until the function's inline budget runs out. Use `#pragma inline_depth(0)` (or `5`) only when a known helper/synthetic function must be forced out-of-line or capped.
- **Shared headers**: changing a shared header or adding a virtual/overload can regress unrelated functions. Always run `tools/check.sh` + `tools/baseline.sh` before finishing.
