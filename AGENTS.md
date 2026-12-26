# Instructions for AI coding assistants

For the assistant (Claude Code, Codex, Cursor, Copilot and others) that helps someone with this repository.
[CONTRIBUTING.md](CONTRIBUTING.md) has the rules for everybody. Explain what you do to people who are new to this.

## What this project is

The 1998 Windows game A2 Racer II (Davilex, v1.01): the C++ of its race program `spel.dat`, rebuilt to the same bytes, and a port in C to
Linux (SDL2, OpenGL) and the browser (WebAssembly). The port is an engine of its own and does not use `src/`.
[docs/PLAN.md](docs/PLAN.md) says what is left.

## Rules that are never broken

1. **No game or compiler files in git.** The disc image, `.work/` and anything extracted from the game stay out.
2. **Every function keeps matching.** After a change in `src/`, `tools/check.sh` has to pass.
3. **No inline assembly.** `src/` is C++ that a developer could have written.
4. **Never claim a result you have not seen.** Run the check and quote it. A near miss is not a match.
5. **Never present an inference as fact.** Label findings CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE, and give the address or
   experiment they rest on. Evidence from the binaries and from running the game comes before outside documentation.
6. **Generated files are never edited by hand:** everything in `docs/progress/`, and the count in the README's status block
   (`tools/msvc/progress.py` writes them).
7. **Never change the original files** in `.work/game`. `data/original.sha256` has the checksums of the two programs.

## Where things are

- `docs/MATCHING.md`: the workflow, and which spellings made Visual C++ 5.0 produce the game's code. Read it before working in `src/`.
- `docs/COMPILER.md`: how to set up the compiler.
- `docs/research/`: `discoveries.md`, `hypotheses.md` and `open-questions.md`. Search them before you investigate something, and write
  important findings there. Prefer a small experiment that tells two hypotheses apart. Do not repeat what is there already.
- `docs/reference/`: file formats, architecture, the executables, the menu, running the original under Wine.
- `data/spel_funcs.tsv`, `data/spel_modules.tsv`: every function, and the source file it belongs to.
- `port/README.md`: the port. Where its behaviour comes from the original, a comment names the address.

## Commands

The setup is in the [README](README.md#setup).

```sh
tools/setup.sh                  # what is missing on this computer
tools/check.sh                  # compile everything and compare it with the game
tools/lint.sh                   # what CI checks besides the port's build
src/check.sh -v                 # the result per function, with the bytes that differ
.work/venv/bin/python -I tools/msvc/show.py spel 0xADDR                               # a function of the original
.work/venv/bin/python -I tools/msvc/fndiff.py spel .work/src/spel/FILE.obj NAME       # ours next to the original
.work/venv/bin/python tools/msvc/progress.py                                          # the progress pages, when a count changes
```

- One check at a time per folder: they share `.work/src/spel`. The Wine prefix in `.work/toolchains` links to that folder too, so a second
  git worktree needs a prefix of its own, with the links `drive_c/work/A2racII/Game` and
  `drive_n/libraries/a2racerii/win3ddp/versie_1` pointing into that worktree. Otherwise you compile the other one's source.

## Pull requests

- Keep it small, and commit each finished step.
- Say in the description that an assistant helped, what you ran, and what it printed.
- Do not upload the game's files or the compiler anywhere. If a step needs that, or a login, leave it to the person.
