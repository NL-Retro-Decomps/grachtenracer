# Worked example: one function from start to match

This walks through `MENullAudioManager::SetVolume` at `0x4a33f0`, a 64-byte function. The game falls back to this silent audio manager when the real one fails to start; `SetVolume` stores the master volume, clamped between 0 and 1. It is the kind of function the [good first functions](https://grachtenracer.retrodecomps.nl/functions?q=vtable%2B&status=todo&claim=unclaimed&min=12&max=64&sort=size) list points to. It is already decompiled, so you can compare your own attempt with the one in `src/engine/audio/menullaudio.cpp`.

## 1. Find out what it belongs to

`data/functions.csv` has a hint for it:

```
004a33f0|64|game|MENullAudioManager::vtable+0x0c
```

So it is the virtual function at offset `0x0c` in the vtable of `MENullAudioManager`. The class name comes from the RTTI in the exe (`tools/analysis/rtti.py` lists every class, its base classes and its vtable). `MENullAudioManager` derives from `MEAudioManager`, and the declaration of both classes in `src/engine/audio/` shows which slot is which.

MSVC 6 writes the functions of one source file next to each other, so the functions just before and after `0x4a33f0` are usually methods of the same class. That tells you which `.cpp` file the function goes in.

## 2. Read the disassembly

```sh
python3 -I tools/analysis/disasm.py orig/GrachtenRacer.exe 0x4a33f0
```

```
004a33f0  fld dword ptr [esp + 4]        ; load the float argument
004a33f4  fcomp dword ptr [0x4eca34]     ; compare with 0.0
004a33fa  fnstsw ax
004a33fc  test ah, 1                     ; was it below?
004a33ff  je 0x4a340b
004a3401  mov dword ptr [ecx + 0x38], 0  ; this->m_volume = 0.0f
004a3408  ret 4
004a340b  fld dword ptr [esp + 4]
004a340f  fcomp dword ptr [0x4ec560]     ; compare with 1.0
004a3415  fnstsw ax
004a3417  test ah, 0x41                  ; below or equal?
004a341a  jne 0x4a3426
004a341c  mov dword ptr [ecx + 0x38], 0x3f800000  ; this->m_volume = 1.0f
004a3423  ret 4
004a3426  mov eax, dword ptr [esp + 4]
004a342a  mov dword ptr [ecx + 0x38], eax         ; this->m_volume = p_volume
004a342d  ret 4
```

Things to notice:

- `ecx` is `this`; MSVC passes it in a register for member functions. `[esp + 4]` is the first argument, and `ret 4` removes one 4-byte argument.
- `0x3f800000` is `1.0f` written as an integer. To decode one in Python: `struct.unpack('<f', bytes.fromhex('0000803f'))`.
- The member at `0x38` is the volume. Its name is ours, as are most names in this project. The code makes this one clear; write `// name guessed` next to a name whose meaning you doubt.

## 3. Write a first attempt

A natural first version clamps the top first:

```cpp
// FUNCTION: GRACHTEN 0x004a33f0
void MENullAudioManager::SetVolume(float p_volume)
{
    if (p_volume > 1.0f) {
        p_volume = 1.0f;
    }
    if (p_volume < 0.0f) {
        p_volume = 0.0f;
    }
    m_volume = p_volume;
}
```

## 4. Build and compare

```sh
tools/check.sh                       # builds everything and scores all functions
tools/reccmp.sh --verbose 0x4a33f0   # the diff for one function
```

Lines with `-` are only in the original, lines with `+` only in our build:

```
         : +fld dword ptr [esp + 4] 	(menullaudio.cpp:24)
         : +fcomp dword ptr [1.0 (FLOAT)]
         : +fnstsw ax
         : +test ah, 0x41
         : +jne 0xa
         : +mov dword ptr [ecx + 0x38], 0x3f800000 	(menullaudio.cpp:26)
         : +ret 4 	(menullaudio.cpp:32)
0x4a33f0 : fld dword ptr [esp + 4] 	(menullaudio.cpp:28)
0x4a33f4 : fcomp dword ptr [0.0 (FLOAT)]
...
0x4a340b : -fld dword ptr [esp + 4]
0x4a340f : -fcomp dword ptr [1.0 (FLOAT)]
...

0x4a33f0: MENullAudioManager::SetVolume 100% effective match (differs, but only in ways that don't affect behavior).
```

The instructions are all there, but the comparison with 1.0 comes before the one with 0.0. reccmp calls this an effective match: the behaviour is the same and only the order differs. It counts on the website, for half the points (see [Points](../CONTRIBUTING.md#points)).

## 5. Make it match

The original tests for 0.0 first and returns straight after each store, which is an `if` / `else if` / `else` chain:

```cpp
// FUNCTION: GRACHTEN 0x004a33f0
void MENullAudioManager::SetVolume(float p_volume)
{
    if (p_volume < 0.0f) {
        m_volume = 0.0f;
    }
    else if (p_volume > 1.0f) {
        m_volume = 1.0f;
    }
    else {
        m_volume = p_volume;
    }
}
```

`tools/reccmp.sh --verbose 0x4a33f0` now prints `OK!`. That's a 100% match.

Many functions take more tries than this one. When you are stuck, read [the matching notes](COMPILER.md#matching-notes-found-so-far): they list the compiler habits found so far, such as when a float constant becomes `fld [const]` and when it becomes an integer store. Add a note when you find a new one.
