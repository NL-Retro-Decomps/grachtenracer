# Contributing

Thanks for helping. The goal is C++ source that compiles, with Visual C++ 6.0, to exactly the same machine code as the original `GrachtenRacer.exe`, one function at a time. You don't need to know the whole game to start: one small function is a useful pull request.

Progress, the function list and the scoreboard are on [grachtenracer.retrodecomps.nl](https://grachtenracer.retrodecomps.nl).

## Set up

You need your own copy of the game and Visual C++ 6.0 Professional with Service Pack 4. Neither is in this repository, and neither may be added to it. The [README](README.md#setup) explains the setup on Linux, and the Docker route that CI uses.

You work in your own copy of the repository, a fork. Click **Fork** at the top of the [repository page](https://github.com/NL-Retro-Decomps/grachtenracer), then get your fork onto your computer:

```sh
git clone https://github.com/<your-login>/grachtenracer.git
cd grachtenracer
git remote add upstream https://github.com/NL-Retro-Decomps/grachtenracer.git
```

Set the email your commits carry to your GitHub noreply address. Points go to the GitHub account that email belongs to (see [Points](#points)), and the noreply address keeps your real one out of the public history. You find it on GitHub under Settings → Emails, in the form `12345+login@users.noreply.github.com`:

```sh
git config user.email "12345+login@users.noreply.github.com"
```

Check that it works:

```sh
tools/check.sh
```

This builds `build/GrachtenRacer.exe` from `src/`, compares it with the original, and prints the overall progress.

## Pick a function

The easiest start: [issue #22](https://github.com/NL-Retro-Decomps/grachtenracer/issues/22) lists 134 chunk IDs of 11 bytes each, with the recipe. Every one follows the same pattern, so it's a good way to learn the whole loop from claim to merged pull request.

After that, the website lists [good first functions](https://grachtenracer.retrodecomps.nl/functions?q=vtable%2B&status=todo&claim=unclaimed&min=12&max=64&sort=size): virtual methods of 12 to 64 bytes whose class name is known from the exe. The same list from the command line:

```sh
awk -F'|' '$3=="game" && $2>=12 && $2<=64 && $4 ~ /vtable\+/' data/functions.csv
```

You can sign in on the website and claim the function, so two people don't do the same work. Claiming is optional. A claim lasts 7 days and you can hold 20 at a time. Claims are advisory: if someone else finishes the function first, their pull request still counts.

Next to it in the exe you'll often find the rest of its class. MSVC writes the functions of one source file next to each other, so once one method of a class is done, its neighbours are easier.

## Write it

Start each piece of work on a new branch, from an up-to-date `main`:

```sh
git switch main
git pull upstream main
git switch -c <branch-name>         # a short name for your change, for example pickup-ctor
```

[docs/EXAMPLE.md](docs/EXAMPLE.md) takes one function from disassembly to a 100% match. New to decompiling or to assembly? [docs/LEARN.md](docs/LEARN.md) lists videos and guides to start with. In short:

1. Disassemble it: `python3 -I tools/analysis/disasm.py orig/GrachtenRacer.exe 0x004a33f0`.
2. Write C++ in the file for its class, under `src/`. The engine (classes starting with `ME`) goes in `src/engine/`, the game itself in `src/game/`.
3. Put a [reccmp annotation](docs/MATCHING.md#annotations) above it: `// FUNCTION: GRACHTEN 0x004a33f0`. Use `STUB` while the body is only a placeholder.
4. Compare: `tools/reccmp.sh --verbose 0x004a33f0` shows the difference with the original, instruction by instruction.
5. Change the code and compare again until it says `OK!`.

Looking for a function that is almost done? `python3 -I tools/analysis/screen.py --partials` lists the claimed functions below 100%, fewest differing lines first, and says what still differs (run `tools/check.sh` first).

No Wine or Visual C++ yet? You can try a function in the browser on decomp.me, which has the same compiler: [docs/DECOMPME.md](docs/DECOMPME.md) explains the settings. Only our own comparison counts: run `tools/reccmp.sh` if you can, and CI runs the same comparison on your pull request.

A diff of a few lines that won't close (statement order, parentheses, a float expression)? `python3 -I tools/permute.py <address>` tries those rewrites for some minutes and writes what came closer to `build/permute/`. Read each suggestion before you use it: a rewrite can change what the code does, and the code must still look like something a 2000 developer wrote.

Conventions:

- Unknown members are named after their offset (`m_unk0x38`), unknown virtual functions after their vtable slot (`VTable0x14`), parameters start with `p_`.
- Class names come from the RTTI in the exe. Almost all other names are ours, chosen from what the code does, and can still change. Write `// name guessed` only next to a name whose meaning is in doubt. Older code has it on almost every name; remove it when you have checked what the name stands for.
- Classes get `// VTABLE:` and `// SIZE` comments, and a `DECOMP_SIZE_ASSERT` in the `.cpp` file.
- Write C++ the way a developer in 2000 would have. No inline assembly: CI rejects `__asm`, `_emit` and `__declspec(naked)`, because pasting the original bytes would match without decompiling anything.

[docs/COMPILER.md](docs/COMPILER.md#matching-notes-found-so-far) lists what we have learned about the compiler so far, for example why a float constant sometimes becomes an `fld` and sometimes an integer store. If you find something new, add it there in your pull request.

## Working with an AI assistant

We encourage using AI, also if you are new to C++. The rules for all our projects are in [Using AI](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md#using-ai): among other things, what we call slop, and when an agent needs permission. [AGENTS.md](AGENTS.md) tells the assistant how this project works: the rules, the commands, and how to read a comparison. Codex, Cursor and Copilot read it by themselves; Claude Code reads it through `CLAUDE.md`. A good first question is: "Help me match the function I claimed, 0x004a33f0, and explain each step."

You stay responsible for the result:

- Run `tools/reccmp.sh --verbose <address>` yourself and read the result. Only `OK!` is a match.
- Say in the pull request description that an AI assistant helped.
- Be ready to answer review questions about the change. If you can't explain a line, ask the assistant to explain it before you open the pull request.

If you run more than one assistant session, or work on two things at once, give each its own folder with `tools/worktree.sh <branch>`. Otherwise one session can switch the branch under the other. [docs/MATCHING.md](docs/MATCHING.md#helper-scripts) lists the other helper scripts.

## Open a pull request

When `tools/reccmp.sh --verbose <address>` prints `OK!` and `tools/check.sh` still runs through, check that no other function got worse. `tools/baseline.sh` compares your build with main's, the way CI will (it needs the [GitHub CLI](https://cli.github.com), logged in), and must print `no regressions`. Then commit and push your branch:

```sh
git add <the files you changed>
git commit -m "Match <Class>::<Method> (<address>)"
git push -u origin <branch-name>
```

On GitHub, your fork then shows a **Compare & pull request** button. Check that the pull request goes to `NL-Retro-Decomps/grachtenracer`, branch `main`, write what you did in the description (see [Working with an AI assistant](#working-with-an-ai-assistant) if one helped), and open it. To change something after a review, commit on the same branch and push again: the pull request updates by itself.

By opening a pull request you agree that your contribution is published under the [GNU General Public License, version 3 or later](LICENSE) with the section 7(b) attribution term in [NOTICE.md](NOTICE.md). Keep it to one class or a few related functions, so it is easy to review.

CI then builds the exe on the project's server and:

- rejects inline assembly in `src/`,
- fails if any function got worse than it is on `main`, so check the summary if you touched shared headers,
- shows the progress numbers in the summary of its run (the **Checks** tab of the pull request).

CI runs on our own server because the compiler and the exe can't be downloaded in CI. For a pull request from a fork it uses only your files in `src/`; the tools and the build always come from `main`. A maintainer may have to start the check the first time; until then it shows as waiting for approval. [docs/CI.md](docs/CI.md) has the details.

Changes outside `src/` (the build, the tools, the workflows and `data/`) always get a review from a maintainer, because they can change how progress is counted.

## Points

When your pull request is merged, the build of `main` reports to the website and the scoreboard updates.

- A function that reaches 100% for the first time is worth its size in bytes. Functions under 8 bytes are worth 4 points.
- An effective match (same behaviour, different register use or order) is worth half. Whoever later takes it to 100% gets the other half.
- Points go to the author of the pull request, the GitHub accounts that wrote its commits, and anyone named in a `Co-authored-by:` line with their GitHub noreply address (`12345+login@users.noreply.github.com`). They are split equally.
- Points are never taken away, also not when a function gets worse later. Matching it again doesn't earn them twice.

## Questions

Open an issue on GitHub. A wrong guess in a name or a half-finished class is fine to propose in a pull request too; say what you're unsure about in the description.
