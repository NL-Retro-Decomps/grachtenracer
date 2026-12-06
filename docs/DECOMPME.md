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
| Flags | `/TP /O2 /Ob2 /GX /GR /MT` |
| Diff label | the function's decorated name, for example `?SetVolume@MENullAudioManager@@UAEXM@Z` |

The flags are the ones the game was built with ([COMPILER.md](COMPILER.md)).
`/TP` makes the compiler treat the scratch as C++.

You can find the decorated name by compiling your first attempt on decomp.me: it
is the name of the function in the compiled output.

## The target assembly

decomp.me wants the original function as GNU assembler source in Intel syntax.
`tools/decompme_target.py` writes it for you:

```sh
.venv/bin/python -I tools/decompme_target.py 0x4a33f0
```

Paste its output into the "Target assembly" box. It also prints the diff label
to use. What the script does:

- Jumps inside the function go to labels, and switch tables after the function
  become `.long` lines that point at those labels.
- Float and double constants get the compiler's own names, such as
  `__real@4@3fff8000000000000000` for `1.0f`.
- Calls and data get their decorated names when our build has them. Run
  `tools/check.sh` first; the first run of the script then reads the names from
  the build, which takes a minute under Wine.
- Anything it can't name becomes `FUN_<address>` or `DAT_<address>`, listed at
  the top. Replace those with the decorated names your C++ uses: compile once
  on decomp.me and read them from its output. Use `--name` to give the
  function itself its decorated name.
- Where one instruction can be encoded in more than one way, it makes the
  assembler pick the form the original has, so the target has the original's
  bytes exactly.

The script needs only your own `GrachtenRacer.exe` in `orig/` and the Python
packages from `requirements.txt`. Wine, Visual C++ and the build are optional:
without them you get `FUN_`/`DAT_` names instead of decorated ones.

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
