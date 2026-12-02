# Compiler and flags

## Toolchain

**Microsoft Visual C++ 6.0 Professional with Service Pack 4.**

| File | Version | Source |
|---|---|---|
| `cl.exe` | 12.00.8804 | SP4 |
| `c1.dll`, `c1xx.dll` | 12.00.8867 | SP4 |
| `c2.dll` | 12.00.8799 | SP4 `os/system/msvcep.dll` (the Pro/Enterprise back end) |
| `link.exe` | 6.00.8447 (Rich ID 8034) | SP4 |

How we know: the Rich header of a PE file records the C/C++ build number of each object, and that number comes from **`c2.dll`**. Objects we compile with this toolchain get exactly the builds found in `GrachtenRacer.exe`: C++ 8799, C runtime 8797, linker 8034, MASM 7299.

Versions ruled out:
- VS6 RTM (c2 8168)
- VS6 SP5 (Pro c2 8966). SP5 was also released after the game was built on 2000-10-13.
- the Standard edition, which has no optimizer
- VC++ 5.0

## Flags

```
cl /c /O2 /GX /GR /MT
```

| Flag | Evidence |
|---|---|
| `/O2` | `CModule::UpdateMusic` (0x42f820, 184 bytes) matches with `/O2`. `/O1` gives 27% and `/G6` gives 37%. |
| CPU: default (`/GB` = `/G5`) | `/G5` and the default match. `/G6` does not. |
| `/Ob1` (implied by `/O2`) | Small getters defined in the same file are called, not inlined. `/Ob2` would inline them. This is evidence, not proof. |
| `/GX` | 484 functions use the MSVC C++ EH prolog (`push -1; push handler; mov eax, fs:[0]`) |
| `/GR` | RTTI type descriptors for all game classes |
| `/MT` | CRT and MFC are statically linked (no `MSVCRT.dll`/`MFC42.dll` imports), and TLS is used. The static MFC libraries require `/MT`. |

Still open:
- `/O2` and `/Ox` produce the same code per function. `/O2` adds `/Gy` and `/GF`, which only show up at link time (function order, string pooling). The VC6 Release default is `/O2`, so we assume that.
- Whether the engine (`ME*`) and the game (`C*`) were built with the same flags. Test one engine function once the engine headers exist.

## Reproduce

```sh
tests/flags/run.sh               # default: /O2 /GX /GR /MT
tests/flags/run.sh "/O2 /G6"     # try another flag set
```

The script needs `orig/GrachtenRacer.exe` (SHA-1 `47095d93715433ebafb8e2f585716186d070ff32`) and `toolchain/vs6sp4/`.

## Matching notes found so far

- A float constant that is written as a literal (`x = 4.0f`) compiles to `mov [mem], imm32`. The original's `fld [const]; fstp [mem]` comes from a **named constant** (`static const float kX = 4.0f;`).
- When a derived class does not declare a destructor, its deleting destructor calls an implicit `~Derived` that only stores the base vptr (e.g. 0x464b80).
- `0x4d75d5` is `operator delete`, `0x4b747f` is `_purecall`, `0x4b85f2` is `rand`, `0x4d711d` is `CString::CString(LPCTSTR)` and `0x4d6e24` is `CString::CString(const CString&)`.
- Member initializer lists and assignments in the constructor body compile differently. `: m_a(1), m_b(p) {}` stores the vptr **after** the members, while assignments in the body store it **before** them (e.g. `CPickUp::CPickUp`, 0x463d10).
- Member offsets count the vtable pointer at 0x00 only when our class has a virtual function. A class whose methods are all declared non-virtual gets no vptr, and every member lands 4 bytes too low (`[ecx + 0xc]` instead of `[ecx + 0x10]`). Declare at least one slot `virtual` (e.g. `MEDefVertexBuffer::VTable0x0c`, 0x497900).
- reccmp only scores functions our build actually emits. An inline function, implicit destructor or vtable shows up only when something in our source uses it (e.g. calls the constructor).
- The engine (`src/engine/`, the ME* classes) was built **without `_MBCS`**: `CString ==` inlines `strcmp` there instead of calling `_mbscmp`. build.py drops `/D_MBCS` for that folder.
- The VC6 CD keeps six STL headers under 8.3 names (`XCEPTION` for `<exception>`, `FCTIONAL`, `ALGRITHM`, ...). build.py copies them to `build/include/` under their real names, so `<vector>` works.
- `vector::pop_back()` is `erase(end() - 1)` and loads `_Last` once; writing `erase(end() - 1)` yourself loads it twice.
- A float argument pushed with `fld; push ecx; fstp [esp]` comes from an inline getter (`s->GetX()`); a plain member gives `mov eax, [mem]; push eax`.
- A struct copied to the stack and read back field by field (rather than kept in registers) points to a user-written copy constructor (see `MEVector3`).
- Inline `operator+`/`operator-` on a three-float struct stage the component math: all three components of `*a - *b` are computed before the next statement touches them (`MEVector3` operators, 0x0046bf50). Plain float temporaries in the same shape are fused per component by c1 and give a different spill pattern.
- For floats that live in memory, VC6 can evaluate the terms of `(a + b)` right to left: `speed2 = (m.m_y * m.m_y + m.m_z * m.m_z) + m.m_x * m.m_x` squares `m_z` first (0x0046bf50). `fld st(0); fmul st(1)` on top of the stack is that first square.
- `fld x; fcomp y; fnstsw ax; test ah, 0x41; je` is what VC6 emits for `x <= y` with x on the stack and y in memory (0x0046bf50). `x == y` instead tests `0x40`.
- 3D positions and velocities are passed as three separate floats, not as a struct.
- The 11-byte functions from 0x401000 on (`mov dword ptr [global], 'XXXX'; ret`) are the start-up code of global objects: chunk IDs such as `MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L');`. They have no `// FUNCTION:` line. Put `// GLOBAL:` on the object and reccmp finds the function through the start-up table (`___xc_a` to `___xc_z`, annotated in `src/library/msvc6.h`). Write `= value`, not `g_id(value)`: reccmp reads the second form as a function declaration (lint: `global_not_variable`). The argument has to be a constant; building the ID from a string (`"SMDL"`) gives byte-by-byte code.
- A `CString` member's default constructor is inlined: it copies the pointer in `_afxPchNil`, which sits at 0x0051b1cc in the exe. reccmp has no name for it in the original and prints `<OFFSETn>`; annotate the global once (in `src/library/msvc6.h`) so both sides print `_afxPchNil`.
- A constructor with objects that have destructors gets an EH state byte. VC6 writes it before every call that can throw, and its value is the number of objects already alive, including the ones whose constructor was inlined (those get a destructor entry but no state store of their own). Model which members really belong to which class and the state values fall out by themselves (0x00401870).
- A destructor gets the same state byte, and it counts down; for the base class or member object at the end it starts a new count (0x00401c70: 4, 3, 2, 1, 0 for the five strings of the derived class, then 5 and -1 for the two of the base). VC6 writes that base destruction inline only when the base destructor is implicit or defined in the class body; one declared in the header and defined in the `.cpp` becomes a call. Five separate members are also not the same code as an array of five: an array is destroyed through `??_M@YGXPAXIHP6EX0@Z@Z`.
- An MFC class's deleting destructor can sit among the game functions, for example `CButton::`scalar deleting destructor'` at 0x461170. VC6 writes the vtable and that destructor into every file that constructs the class, and the linker kept the game's copy. It appears in our build only once the game code that constructs it is decompiled (for CButton: 0x4608f0, 0x4611a0 and 0x462520, which hold several buttons each). Don't add a constructor just to produce it.
- A game class's own `scalar deleting destructor` (for example `CSoundVolumeMenu::`scalar deleting destructor'` at 0x00406bd0) is annotated in the header: declare `virtual ~CYourClass();` and above it write `// FUNCTION: GRACHTEN 0x00406bd0` on one line and the exact symbol name `// CSoundVolumeMenu::`scalar deleting destructor'` on the next. reccmp matches that pair by name, not by line, and the compiler produces the function from the virtual destructor. The name comment may not sit in a `.cpp` (lint: `byname_function_in_cpp`). Write the real destructor in the `.cpp` as usual (with `// STUB:` while its body is a placeholder); putting `// FUNCTION:` on the `X::~X()` definition matches the complete destructor, not the deleting one.
- Releasing a reference-counted member with an explicit `if (m_p) { m_p->Release(); m_p = NULL; }` keeps a second `test ecx, ecx` before the deleting destructor call; the `MERelease` template drops it. Pick the form the original has (explicit: 0x0041a310, 0x0041f0a0; template: 0x0048b1e0).
- A `float` argument that is used again after a call is read from the stack again (`mov ecx, [esp + 8]`), where an `int` would be kept in a callee-saved register. A reload like that hints that the argument is a float (0x0041e9f0).
- A game class's `scalar deleting destructor` (and its vtable) only appears in our build in a file that constructs the class. If reccmp says "Failed to find a match" for one, declare the class's real constructor and give it a `// STUB:` at its own address (find it by searching the code for stores of the vtable address); its body can stay a placeholder (MEKeyboard: deleting destructor 0x00473250, constructor 0x004731d0).
- In an inlined helper, the branch written first comes first in the code. The DirectX error check `if (hr == DD_OK) return false; print...; return true;` puts the success path first, as the original does; `if (hr != DD_OK) { print...; return true; } return false;` swaps the two blocks (0x00492760).
- The `std::vector` object of this toolchain is 0x10 bytes and its three data pointers sit at +0x04, +0x08 and +0x0c. A vector member declared at 0xa4 reads its begin at [this + 0xa8] and its end at [this + 0xac] (CLevel's child list, 0x44a710), and members after a vector land 4 bytes higher than the declaration suggests (CShutterControl, 0x44f290).
- VC6 keeps a just stored `float` argument on the FPU stack and compares that stack value (`fld [esp + 4]; fcomp`); the original's reload `fld [this + off]` after the store means the member is `volatile` (CChaseCamera::FUN_0043e630, 0x43e630). With `volatile` a `mov dword ptr [mem], imm32` constant store also turns into a load through a register, though from our data symbol rather than the original's constant pool.
- A group of float stores fed by loads done up front (`fld b; fld a; ...; fstp a; ...; fstp b`) comes from plain `float` locals that are read again later; assigning straight from the source fields interleaves the loads and stores (0x44a1e0).
- The linker folds identical one-instruction members into one copy: 0x0042bc20 (`mov eax, [ecx]; ret`) is both `CString::operator char const *` (annotated as `LIBRARY` in `src/library/msvc6.h`) and the getter of the 4-byte holder at `CMenuModule::m_0x30`. Give the holder its own one-line getter annotated `0x0042bc20`; decomplint prints a `duplicate_offset` warning, and reccmp then pairs the menu calls against that claim while `MEDebugPrint` still pairs against the `LIBRARY` copy. A call of the implicit `CString` conversion on our side goes to the MFC copy, not to the claimed one.
- Where a virtual is declared decides which `.obj` grows its `.rdata`, and a vftable that scores 1.0 can drop when the linker starts padding our table with a zero: reccmp sizes a vftable from the gap between symbols and reads that padding as an extra entry, which can never match (MEReferencable's `vftable`, 0x004ec99c). If an untouched vftable drops, move the new virtual from a base class declared in an early file to the leaf classes or a class in a file that links later.
- A shared virtual slot whose body is `mov al, 1; ret` (0x00406a30, `shared:` in `data/functions.csv`) is compiled once for all classes. Claim the address once and declare the virtual in each class whose original vtable carries the slot at that offset; a class whose own first virtual already sits there keeps its old declaration.
- A vtable slot of exactly five bytes that is `jmp <another function>` (0x0043fa70 for `CEditControl::vtable+0x0c`) is the linker's fold: the derived class overrode the virtual with exactly what the base already does, and the linker kept one copy and left a jump. Write the override as a qualified call of the base and nothing else (`METextControl::VTable0x0c();`); VC6 makes that the same five-byte jump. VC6 really does fold identical virtuals: two classes with the same inline virtual body end up with one function and both vtables pointing at it.
- Some files call `MEReferencable::Release` (the out-of-line copy 0x00404530) where other files inline it. VC6 wrote both from one habit: the standalone copy is what you get in a file that turns inlining off, `#pragma inline_depth(0)` around the function (directorcamera.cpp). Its body, and the shape of the inlined copies, come from: `int count = --m_refCount; if (m_refCount == 0) delete this; return count;` — comparing the member (not the local) is what lets `mov esi, eax; jne` reuse the `dec` flags and keeps the `push esi`/`mov eax, esi; pop esi` return frame.
- When the original calls a function reccmp cannot name (`call <OFFSET3>`), the call only pairs once you claim the target with a `// FUNCTION:` line; without the claim the two sides print different names and a 100% function scores 95% (CDirectorCamera::VTable0x44, 0x0043f5b0).
- STL template members shared by several functions only survive the linker when some function calls them out of line. When the real caller is not decompiled yet, `&Class::member` in a file-static pointer-to-member instantiates the shared copy (VC6 does not inline an address-taken member); VC6 cannot take a destructor's address, so keep those with a static object (its CRT start-up stub registers the destructor) or an explicit `obj.~Class()` inside `#pragma inline_depth(0)`. The instantiations keep their normal inlined bodies regardless.
- When two overloads of one template are claimed (`insert` at 0x00408590 and 0x00408760), write the mangled name (`?insert@?$vector@...`) after the `// TEMPLATE:` line; the plain name matches the wrong overload. Implicit members (`operator=`, copy constructor) are claimed like other compiler-synthesized functions with a `// SYNTHETIC:` name pair.
- VC6 does not inline through an inlined function: mark the constructor of a member object `__forceinline`, or its own members' constructors (`CGameInfoRecord`'s and `CKeyRaw`'s in `CGameInfoBlock`) turn into calls (CGameInfo's constructor, 0x00401870). `#pragma inline_depth(2)` does not help; `CKeyDef`'s constructor, which lives in another `.cpp`, stays a call either way and that is what the original does too.
- Appending one character to a `CString` (`str += (char) x`) is the inline `CString::operator+=(char)` of AFX.INL; one folded copy sits at 0x004d7425 and calls `ConcatInPlace(1, &ch)` (0x004d739f). Claim it with a `// LIBRARY:` line (mangled `??YCString@@QAEABV0@D@Z`, `??A` is `operator[]`), otherwise every call prints `<OFFSET3>` and the function stops at 91% (MEIffID::GetIdString, 0x00403040). `ConcatInPlace` itself is not claimed yet, so 0x004d7425 itself reads 88.89%.
- A global float initializer that VC6 did not fold (`fld [const]; fmul [const]; fstp [global]`) multiplies a named `static const float` by a literal; give the constant its own `// GLOBAL:` line so the load pairs (0x0045cdf0). `sin(3.1415927f * 0.2f)` keeps the product in double precision (0.62831855759...), which `3.1415927f / 5.0f` and `MEDegToRad(36.0f)` do not (0x00430bd0).
- `new DWORD[a * b]` with the count written inline gives `shl ecx, 2; push ecx`; with the count in its own local VC6 writes `lea edx, [ecx*4]; push edx` (MEMixerLine::Open, 0x00471a40).
- `neg cl; sbb ecx, ecx; and ecx, 4; or ecx, 1` is `(p ? 4 : 0) | 1`; `p ? 5 : 1` ends in `inc` instead (0x004a3fa0). A flag that is stored with `sete al; test al, al; sete bl` is a `bool` local holding the opposite test, negated at each use (`bool silent = x == 0; f(!silent);`, 0x004a1610).
- An `HRESULT` the original keeps in a register across a temporary's destructor (`mov esi, eax; ...; call ~CString; test esi, esi; setge al`) is a local: `HRESULT r = f(GetName()); return r >= 0;` returning the comparison directly evaluates it before the destructor (0x004a44a0). `throw "text"` uses the throw info `_TI2PAD`, annotated in `src/library/msvc6.h` (0x004a3d90).
- A key slot read as a `std::vector` (the `CKeyRaw` casts) moves registers depending on how it is cast. `std::vector<T>& r = *(std::vector<T>*) &m;` keeps the data pointer in a different register than a real member does; casting at each use, `((std::vector<T>&) m)[...]`, gives the code of a real member (CGameInfoBlock::GetRandomValue, 0x00402920). A loop that reloads the data pointer each pass (`mov edi, [ecx + 0x60]` inside the loop) reads it through the slot instead, `((T*) m.m_unk0x04)[i]` (0x004028e0, 0x00401ee0).
- A `delete` that stores the pointer to a stack slot **after** pushing it (`mov eax, [esi + 0x100]; push eax; mov [esp + 0x18], eax; call 0x4d75d5`) is a `std::vector`'s own buffer free, never a hand-written `delete`: `~vector()` is `_Destroy; allocator.deallocate(_First, _End - _First); _First = _Last = _End = 0;` and the slot is `allocator::deallocate`'s parameter. A hand-written `delete (unsigned char*) p;` (with or without a local) never spills. VC6's `vector` is **0x10** bytes, `_A allocator;` first (`INCLUDE/VECTOR` line 241) and `_First/_Last/_End` at +4/+8/+0xc, and its default constructor writes one garbage byte for that empty allocator member - the same `mov byte ptr [obj], al; mov [obj+4], 0; ...` the `KeyDefaults` trick imitates. `explicit vector(const _A& _Al = _A())` (line 39) is byte-for-byte 0x0048d010, and `~vector<unsigned long>` is 0x00402fe0 (see also `~CGameInfo`, 0x00401b00, and `~CGameInfoBlock`, 0x004027b0). VC6 expands `~vector` down to `operator delete` only **two inline levels deep**, so a slot wrapper class of its own (`CKeyDef`) loses the spill in the destructor of the class that holds it, and `#pragma inline_depth(3)` or `__forceinline` on that wrapper destructor does not help (2026-12-02: `~CGameInfoBlock` went 87% -> 68-80% on every try). Making the slots plain `std::vector` members fixes `~CGameInfoBlock` but makes the loader's constructor call the STL's own instantiation instead of 0x0048d010, which costs `CGameInfo::CGameInfo` (0x00401870) 4%; `0x00402fe0` is now annotated on a wrapper (`CKeySlot`) that only the explicit `slot.~CKeySlot()` in a stub body keeps in the build.
- A constructor defined in the class body can still have an out-of-line copy in the exe (0x00402e10 for `CGameInfoRecord`, called from not-yet-decompiled code at 0x00402a42) while other places inline it (0x00401870). Annotate the body in the header with `// FUNCTION:`; VC6 only emits the copy when something references it, and it inlines the constructor at every direct call site. A local stack array of two or more objects (see the `CGameInfoRecord rgRecords[2]` in the `ReadGameInfo` stub) makes the compiler call it out of line so the copy exists. `new Derived` does not: VC6 inlines an inline base constructor into the synthesized derived constructor.
