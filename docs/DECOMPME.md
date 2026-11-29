# Trying a function on decomp.me

[decomp.me](https://decomp.me) compiles your C++ in the browser and shows the
difference with the original next to it. You don't need Wine or your own copy of
Visual C++ for it. Its "Microsoft Visual C/C++ 6.0 SP4" compiler is the same
`CL.EXE`, `C1XX.DLL` and `C2.DLL` as ours, byte for byte, so a match there is a
match here too.

decomp.me is a public site: a scratch can be seen by anyone with the link. Only
put one function's assembly in it, never the exe or game files.

An example that matches: [MENullAudioManager::SetVolume](https://decomp.me/scratch/CAzkA), the function from [EXAMPLE.md](EXAMPLE.md).

## Settings

| Field | Value |
|---|---|
| Platform | Windows (9x/NT) |
| Compiler | Microsoft Visual C/C++ 6.0 SP4 (`msvc6.4`) |
| Flags | `/TP /O2 /GX /GR /MT` |
| Diff label | the function's decorated name, for example `?SetVolume@MENullAudioManager@@UAEXM@Z` |

The flags are the ones the game was built with ([COMPILER.md](COMPILER.md)).
`/TP` makes the compiler treat the scratch as C++.

You can find the decorated name by compiling your first attempt on decomp.me: it
is the name of the function in the compiled output.

## The target assembly

decomp.me wants the original function as GNU assembler source in Intel syntax.
Start from the disassembly:

```sh
python3 -I tools/analysis/disasm.py orig/GrachtenRacer.exe 0x4a33f0
```

and change it in four ways:

1. **Put the decorated name in quotes**, because it contains `?` and `@`. It is
   the label at the top:
   ```
   .globl "?SetVolume@MENullAudioManager@@UAEXM@Z"
   "?SetVolume@MENullAudioManager@@UAEXM@Z":
   ```
2. **Remove the addresses and bytes** at the start of each line.
3. **Jumps go to labels** (`je .L1`) instead of to addresses (`je 0x4a340b`).
   Put `.L1:` on the line it jumps to.
4. **Addresses of data and other functions become names.** The compiler gives a
   float constant a name like `__real@4@3fff8000000000000000` (for `1.0f`), and
   a call goes to the decorated name of the function it calls. Write the name in
   quotes inside the brackets:
   `fcomp dword ptr ["__real@4@3fff8000000000000000"]`. The names are in our
   build's output, or in the compiled output on decomp.me once your C++ uses the
   same constant or call.

## The context

The context box holds the declarations the function needs, such as the class
with its members at the right offsets. Copy them from the headers in `src/`.
decomp.me has the C, C++ and Windows headers of Visual C++ 6.0, but not MFC: if
the function uses `CString` or another MFC class, declare the parts it uses
yourself.

## When it matches

When decomp.me shows a full match, put the function in its file under `src/`
with its `// FUNCTION:` annotation. Only our own comparison counts for the
scoreboard: run `tools/reccmp.sh --verbose <address>` if you have the setup, and
CI runs the same comparison on your pull request. Mention the scratch link in your pull request, it helps the review.
