# Contributing

Thanks for helping. The [general guide](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md) has the rules for all our
repositories: no game or compiler files, no pasted machine code, and only claim what you have checked. This page has what is particular to
A2 Racer II. [docs/PLAN.md](docs/PLAN.md) lists what is left.

## Play and report

Play the game [in the browser](https://a2racer2.beroports.nl/) or on Linux with `port/play.sh`, using your own copy. Open an issue when
something is wrong, or different from the original.

## Match a function

This needs the game, Wine and Visual C++ 5.0 ([README, Setup](README.md#setup)). The functions that are left are near misses: they compile,
but some instructions differ. Pick one on the
[progress page](https://nl-retro-decomps.github.io/a2racer2/progress/SPELPROGRESS.HTML), where you can also see the difference.
[docs/MATCHING.md](docs/MATCHING.md) explains the workflow.

```sh
tools/check.sh
```

This names every function that you gained or lost. Can't run it? Open the pull request anyway and say so; a maintainer runs it.

## Work on the port

You need CMake, a C compiler, SDL2 and OpenGL, not the 1997 compiler. `tools/setup.sh --port` checks that.
[port/README.md](port/README.md) explains how the port works. It is an engine of its own, so a change there cannot break a match.

## Research

`docs/research/` and `docs/reference/` hold what we know about the original. Give each finding a label (CONFIRMED, STRONGLY SUPPORTED,
LIKELY or SPECULATIVE) and the address or experiment it rests on.

## Pull requests

Fork the repository, make a branch from `main` and open a pull request. CI builds the port for Linux and the web and runs
`tools/lint.sh`. By opening it you agree to publish your contribution under the [MIT license](LICENSE).

We encourage using AI, and you stay responsible for the result: see
[Using AI](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md#using-ai). [AGENTS.md](AGENTS.md) has the instructions for
your assistant.
