# Local AI Decomp Workflow

> Focused operating guide for local or smaller coding models (Ollama, llama.cpp, vLLM, Pi, Aider, OpenCode, Cline, etc.) working on `grachten-racer-re`.
> All rules in [AGENTS.md](../AGENTS.md) still apply.

---

## 1. Hard Skip List (Abort Immediately)
Do **NOT** waste turns trying to decompile these shapes — skip them and pick another target:
1. **32-byte CRT guarded initializers** touching `0x527838` and `atexit(0x00403030)` (compiler-generated per-TU `std::ios_base::Init` stubs).
2. **5-byte `jmp` thunks** to MFC/CRT destructors (e.g. `jmp 0x4d840d` / `CDialog::~CDialog()`) that are not normal virtual overrides.
3. **Functions tagged `asm`** in `tools/analysis/screen.py` (`cpuid`, `rdtsc`, `frndint` — inline assembly is forbidden).
4. **Compiler-synthesized `SYNTHETIC` functions** (implicit copy constructors, STL `_Tree`/`vector` internals, `scalar deleting destructor` stubs) unless explicitly assigned.
5. **Unwritten monoliths (> 1,000 bytes)** unless you are specifically working on a near-match partial where the structure already exists.

---

## 2. Target Selection (Partials First!)
Most functions in the binary are already matched, so almost all remaining small `todo` functions are compiler-generated traps.
**Pick from near-match partials first:**

```sh
python3 -I tools/analysis/screen.py --partials --max-lines 20
```

Best targets for local models (in priority order):
1. **`kind = names`** (2–10 lines): wrong callee, missing global/vtable/string annotation.
2. **`kind = order` / `fpu` / `stack`** (2–15 lines): C++ logic is already written; only statement order, parentheses, named locals, or `static const float` needs adjustment.
3. **`kind = code`** (<= 15 lines): small control-flow or helper mismatch.

When checking if an address is already done, run `tools/reccmp.sh --verbose <address>` — **only skip if reccmp already prints `OK!` (100% match, no `effective match` line)**. Do not skip a function just because `// FUNCTION:` already exists in `src/` (it may be a partial below 100%).

---

## 3. Context Budget Rules
- Read [docs/COMPILER_COMPACT.md](COMPILER_COMPACT.md) (~1k tokens) **instead of** loading all of [docs/COMPILER.md](COMPILER.md) (~190 KB / ~47k tokens).
- Only `grep -ni <keyword> docs/COMPILER.md` when you hit a specific edge case.
- **Never `grep` over `build/`** — it contains large `.json`, `.pdb`, and `.obj` files and will time out. Only search `src/`, `data/`, and `docs/`.
- Read only the target function's `.cpp` section and its class `.h` file.

---

## 4. Tight Single-Function Edit Loop
Do **NOT** run full `tools/check.sh` on every edit (it is slow and noisy). Use the tight loop:

1. **Inspect the diff:**
   ```sh
   tools/reccmp.sh --verbose 0x<ADDR>
   ```
2. **Make ONE focused edit** in `src/` based on the diff and `docs/COMPILER_COMPACT.md`.
3. **Rebuild and re-diff only that function:**
   ```sh
   .venv/bin/python -I tools/build/build.py && tools/reccmp.sh --verbose 0x<ADDR>
   ```
4. **Check if the diff shrank:**
   - If the diff got **worse**, revert that edit immediately before trying another idea.
   - If `reccmp` prints `OK!` (100%), you are done with this function!

---

## 5. Hand Off Micro-Tweaks to `permute.py`
Do **NOT** spend 10+ LLM turns guessing VC6 register allocation or x87 scheduling tweaks.
Once you are within **<= 15 differing lines** of `order`, `fpu`, or `stack` diffs (and the logic/calls are semantically identical):

```sh
python3 -I tools/permute.py 0x<ADDR> --minutes 5
```

Inspect the best candidate in `build/permute/<addr>/`: keep it only if it is clean VC6 C++ and semantically equivalent, then confirm with `tools/reccmp.sh --verbose 0x<ADDR>`.

---

## 6. Starter Prompt Template
Copy-paste this into any local coding agent and replace `<ADDR>` and `<NAME>`:

```text
Match 0x<ADDR> (<NAME>) to 100%.

Rules:
- Read docs/COMPILER_COMPACT.md first (do NOT read all of docs/COMPILER.md; only grep it by keyword if needed).
- Never grep build/.
- Start by running: tools/reccmp.sh --verbose 0x<ADDR>
- Read only the target function and its class header, explain what differs in 2 sentences, then make ONE focused edit at a time.
- After each edit, rebuild and re-diff fast:
  .venv/bin/python -I tools/build/build.py && tools/reccmp.sh --verbose 0x<ADDR>
- If an edit makes the score worse, revert it immediately.
- Once down to <= 15 lines of order/fpu/stack diffs, run: python3 -I tools/permute.py 0x<ADDR> --minutes 5
- Stop after 5–8 attempts (or when reccmp prints OK!) and show the exact reccmp result line. Do not commit.
```

---

## 7. Verification Before Opening a PR
Only after matching your target function(s):
```sh
tools/check.sh
tools/baseline.sh          # must print "no regressions"
python3 -I tools/lint_sources.py src
```
Never claim a match you did not observe in `reccmp` output.
