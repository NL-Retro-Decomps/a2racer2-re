# A2 Racer II

<!-- status -->
| Matching | Port | Progress |
|---|---|---|
| 1577 of 1662 functions (94.9%) of the race program | [Play in the browser](https://a2racer2.beroports.nl/) | [All functions](https://nl-retro-decomps.github.io/a2racer2/progress/SPELPROGRESS.HTML) |
<!-- /status -->

**The game is not included.** You need your own copy of A2 Racer II. Nothing here changes or redistributes the original files.

<img src="docs/media/cover.jpg" align="right" width="200" alt="The original Dutch box cover of A2 Racer II">

A study of the 1998 Windows racing game **A2 Racer II** (Davilex; the Dutch release, v1.01): its race program in C++, rebuilt to the same
bytes, and a port in C that plays the whole game on Linux and in the browser.

![The port: at 160 km/h into a police car parked under a bridge, then the racers pass and the police go after them](docs/media/police.gif)

The matching half rebuilds the C++ of `spel.dat`, the renamed race program, function by function. The research notes say how the original
works, from its binaries and from running it under Wine.

The port is a new engine in C (SDL2, OpenGL) that reads the original game data unchanged. It has the intro video, the menu, the races, the
results and the ending. The same sources build for the web with Emscripten.

<p>
  <img src="docs/media/amsterdam.jpg" width="32%" alt="Leaving Amsterdam at dusk, office blocks ahead">
  <img src="docs/media/tunnel.jpg" width="32%" alt="Through a motorway tunnel at 179 km/h">
  <img src="docs/media/plane.jpg" width="32%" alt="A KLM jumbo crossing the motorway">
</p>

All of these are the port, on the first stage, Amsterdam - Den Haag.

## Play

You need CMake, a C compiler, SDL2 and OpenGL. Point the launcher at the game's
data directory (the installed game, or the `data` folder of the CD or the
extracted disc image: the one with `spel.dat` and `RCS.IMG`):

```sh
port/play.sh <game data dir>                # 1280x960 window
port/play.sh <game data dir> --fullscreen
port/play.sh <game data dir> --fresh        # forget the saved careers
```

It builds the port the first time. Your game directory is never written to:
the game plays from a copy in `~/.local/share/a2racer2` (or `$A2_PLAY_DIR`),
which also keeps your careers between runs.

### In the browser

Play it at <https://a2racer2.beroports.nl/>, with your own copy of the game, or build the page yourself:

```sh
port/web/build.sh    # needs Emscripten (emcc)
port/web/serve.sh    # then open http://localhost:8080/a2racer2.html
```

The page asks for your A2 Racer II folder once and keeps the files it needs
in the browser's storage.

## Matching decompilation

<a href="https://nl-retro-decomps.github.io/a2racer2/progress/SPELPROGRESS.HTML"><img src="docs/progress/SPELPROGRESS.SVG" width="40%" alt="spel.dat: the share of the game's own functions that compile to the original's bytes"></a>

The original's C++ is rebuilt function by function until it compiles to the same bytes with the game's own compiler: Visual C++ 5.0,
`cl /GX /O2 /Ob2 /ML`, under Wine. The work is on `spel.dat`, the race; `menu.dat`, the menus, comes after it.

The [progress page](https://nl-retro-decomps.github.io/a2racer2/progress/SPELPROGRESS.HTML) lists every function: search it, filter it by
source file, and click a near miss to see its instruction diff against the game. [`PROGRESS.md`](docs/progress/PROGRESS.md) has the same
numbers as tables. [`docs/MATCHING.md`](docs/MATCHING.md) describes the workflow and [`docs/COMPILER.md`](docs/COMPILER.md) the compiler.

```sh
tools/check.sh                                       # compile everything, and name each function that no longer matches
src/check.sh -v                                      # the result of every function
.work/venv/bin/python tools/msvc/progress.py         # rewrite the progress pages and the number above
```

## Setup

For the port you need CMake, a C compiler, SDL2 and OpenGL, and nothing below.

To compile and compare the original program you also need Wine, Python 3, your own disc and Visual C++ 5.0, which is not included
([`docs/COMPILER.md`](docs/COMPILER.md) says how to put it in `.work/toolchains/vc50/`). From the root of the repository:

```sh
mkdir -p .work && cp -r "<the CD's data folder>" .work/game
python3 -m venv .work/venv && .work/venv/bin/pip install capstone pillow
tools/setup.sh      # says what is still missing, and checks that your version of the game is ours
```

The research was done on the Redump disc image *A2 Racer II (Netherlands) (v1.01)*. Some of the research tools also need `pefile`,
`unicorn` or `numpy`, and some run inside gdb. The original runs under Wine without the CD, which makes side-by-side comparisons possible:
see [`docs/reference/runtime-wine.md`](docs/reference/runtime-wine.md).

## Layout

| Path | Contents |
|---|---|
| `src/spel/` | The matching decompilation of `spel.dat`, one file per original source file |
| `src/win3ddp/` | A header of the 3D library, which the game compiled from its own directory |
| `port/` | The C port; [`port/README.md`](port/README.md) is its detailed manual |
| `port/web/` | The WebAssembly build |
| `port/a2tools/` | Python tools for the game's archives, images, sprites and car data |
| `tools/` | Setup and checks, disassembly helpers, emulation and gdb scripts; `msvc/` compiles, compares and reports |
| `data/` | Function lists, source-file map, checksums, CD inventory; `captures/` has recordings of the original |
| `docs/` | [The plan](docs/PLAN.md), [matching](docs/MATCHING.md) and [the compiler](docs/COMPILER.md) |
| `docs/research/` | [Discoveries](docs/research/discoveries.md) with their evidence, [hypotheses](docs/research/hypotheses.md), [open questions](docs/research/open-questions.md) |
| `docs/reference/` | File formats, architecture, the executables, the menu, running the original |
| `docs/progress/` | The generated progress pages |

## Contributing

[`CONTRIBUTING.md`](CONTRIBUTING.md) says how to help, and [`docs/PLAN.md`](docs/PLAN.md) what is left.

Each finding in the notes is labelled CONFIRMED, STRONGLY SUPPORTED, LIKELY or SPECULATIVE. An inference is never presented as fact. Where
the port's behaviour comes from the original, its source comments name the address, for example `0x4190d0` for the sky.

## Credits

- The game: Davilex, 1998. The cover image is from IGDB.
- [jaenster/a2racer2-decomp](https://github.com/jaenster/a2racer2-decomp), a Ghidra reconstruction, helped to place functions in their source
  files ([`docs/MATCHING.md`](docs/MATCHING.md), section 7).
- [Capstone](https://www.capstone-engine.org) and [Unicorn](https://www.unicorn-engine.org) disassemble and run the original's code.
- The page uses the fonts [Barlow](https://github.com/jpt/barlow) and [Bungee](https://github.com/djrrb/Bungee).

## License

Our code and notes are under the [MIT license](LICENSE). Versions before 26 December 2026 were published under the GPL, version 3 or later.
The fonts in `port/web/site/fonts/` keep their SIL Open Font License.

The license does not cover the game. A2 Racer II, its data and its box art are the property of their rights holders. This repository
contains no game data and is meant for people who own the game. It is a fan project, not affiliated with Davilex or its successors.
