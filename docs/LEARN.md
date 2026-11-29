# Learn to decompile

New to decompiling, or to assembly? These are videos, guides and references
that help with this project. Each one was opened and checked on 2026-11-29.
Most decomp guides are written for console games; the ones marked
**this project** are closest to what we do: x86 code from Visual C++ on Windows.

If you know a good resource, add it in a pull request, with one line on what it
teaches.

## Start here

- [How the rebuild works](https://grachtenracer.retrodecomps.nl/how): this project on one page, without programming knowledge.
- [docs/EXAMPLE.md](EXAMPLE.md) (**this project**): one of our functions from disassembly to a 100% match, step by step.
- [So I started decompiling LEGO Island...](https://www.youtube.com/watch?v=MToTEqoVv3I) (video, MattKC, **this project**): how a fan started the LEGO Island decomp. That game was also built with Visual C++ on Windows, and our comparison tool, reccmp, comes from that project.
- [Every Level of Reverse Engineering Explained](https://www.youtube.com/watch?v=8vk5z9VAaBQ) (video, Low Level): what reverse engineering is, from simple to hard, as an overview.

## Matching decompilation

- [What matching decompilation is](https://decomp-academy.dev/courses/n64-c/lesson/foundations-what-is-matching) (Decomp Academy): a free course with exercises that are checked by a real compiler in the browser. It is for N64 games (MIPS and the IDO compiler), but the way of working is the same as ours.
- [From first function to 100%](https://learn.decmp.dev/): a free guide that starts with what a decomp is and the legal side, then has a path per console.
- [isledecomp CONTRIBUTING.md](https://github.com/isledecomp/isle/blob/master/CONTRIBUTING.md) (**this project**): how the LEGO Island decomp works, with notes on its old Visual C++ compiler.
- [reccmp](https://github.com/isledecomp/reccmp) and its [annotations](https://github.com/isledecomp/reccmp/blob/master/docs/annotations.md) (**this project**): the tool that compares our build with the original, and the `// FUNCTION:` comments it reads.

## decomp.me

- [docs/DECOMPME.md](DECOMPME.md) (**this project**): our settings, and how to turn a function into a scratch.
- [decomp.me FAQ](https://www.decomp.me/faq): what the site does and how scratches and forks work.
- [decomp.me basics](https://github.com/ACreTeam/ac-decomp/blob/master/docs/decomp_me_basics.md) (Animal Crossing decomp): a short guide to working in a scratch, with matching tips. For a GameCube game, but the tips carry over.

## x86 assembly

- [x86 Assembly Crash Course](https://www.youtube.com/watch?v=75gBFiFtAb8) (video, Hack@UCF): an introduction to x86 assembly.
- [Guide to x86 Assembly](https://www.cs.virginia.edu/~evans/cs216/guides/x86.html) (University of Virginia, **this project**): 32-bit x86 in Intel syntax, the same notation our tools print.
- [Calling conventions](https://en.wikibooks.org/wiki/X86_Disassembly/Calling_Conventions) (Wikibooks, **this project**): how 32-bit code passes arguments, including `thiscall`, where `this` is in `ecx`.
- [Argument passing and naming conventions](https://learn.microsoft.com/en-us/cpp/cpp/argument-passing-and-naming-conventions) (Microsoft, **this project**): the reference for `__cdecl`, `__stdcall`, `__fastcall` and `__thiscall` in Visual C++.
- [An intro to x86-64 reverse engineering](https://nora.codes/tutorial/an-intro-to-x86_64-reverse-engineering/): a hands-on tutorial with small puzzle programs. It uses 64-bit Linux, so the registers and calling convention differ from ours, but reading the code works the same way.

## Tools

- [Ghidra](https://ghidra-sre.org/): a free disassembler and decompiler from the NSA. It reads the exe, finds the functions and shows a first guess at C, which helps you understand a function before you write it the matching way.

## Going further

- [30 Years into Scientific Binary Decompilation](https://www.youtube.com/watch?v=XasallkPQIA) (video, NDSS 2022): a research talk on how far automatic decompilers have come.
- [The Decompilation Wiki](https://github.com/mahaloz/decompilation-wiki): a collection on decompilers and their research, more technical than the rest of this list.
