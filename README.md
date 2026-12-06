# Advent of Code 2026

[![CI](https://github.com/james-g7/Advent-Of-Code-2026/actions/workflows/ci.yml/badge.svg)](https://github.com/james-g7/Advent-Of-Code-2026/actions/workflows/ci.yml)

My own solutions to [Advent of Code 2026](https://adventofcode.com/2026), written in C, with Python for prototyping.

**A note on AI.** Claude, an AI assistant, made the tooling: [`aoc.py`](aoc.py), the day templates in [`templates`](templates) and the [CI workflow](.github/workflows/ci.yml). All the solutions are my own, and no AI was used to solve the puzzles.

## At a glance

- **C, with Python for prototyping.** I do every day in C as practice for my Systems 2 module. On the hardest days I work out the approach in Python first.
- **CI on every push.** C99 builds with gcc and clang, warnings as errors and AddressSanitizer on. Python is linted with Google's pylintrc.
- **One script for everything.** [`aoc.py`](aoc.py) builds, runs, tests and lints both languages the same way on my machine and in CI. Puzzle inputs are never committed.

## Why these languages

**C.** My Systems 2 module uses C, so every day is practice in managing memory myself and building the data structures I need.

**Python.** On the hardest days I work out the approach in Python first, because it is quick to experiment in.

## Progress

| Day | Language    | Stars | Time     | Memory |
|----:|-------------|-------|----------|--------|
| 1 | C           | 2     | O(n + m) | O(m)   |
| 2 | C           | 2     | O(n)     | O(1)   |
| 3 | Python -> C | 1     | O(w^3)   | O(1)   |
| 4 |             |       |          |        |
| 5 |             |       |          |        |
| 6 |             |       |          |        |
| 7 |             |       |          |        |
| 8 |             |       |          |        |
| 9 |             |       |          |        |
| 10 |             |       |          |        |
| 11 |             |       |          |        |
| 12 |             |       |          |        |

n is the size of the input, m the largest number in it and w the side of a square grid. Memory is what a solution uses beyond the input text itself.

## Write-ups

None yet.

<!--
Template for a write-up. Copy it above this comment and fill it in.

### Day N: short title in my own words

**The problem.** What the puzzle asks, in my own words (never quoted).

**My approach.** How I solved it, and why I chose that approach.

**Complexity.** Time and memory, in terms of the size of the input.

**What I learned.** Something new about the language, an algorithm or myself.

**Code:** [C](c/dayNN) | [Python](python/dayNN)
-->

## Running it

### Prerequisites

- **Python 3.12** (3.10 or later works). For linting, install pylint into a virtual environment:

  ```powershell
  python -m venv .venv
  .venv\Scripts\Activate.ps1    # on Linux or macOS: source .venv/bin/activate
  python -m pip install -r requirements-dev.txt
  ```

  After that, `python aoc.py lint` finds pylint in `.venv` by itself, so the environment does not need to be active.

- **CMake 3.20 or later and a C compiler.** On Windows I use the MinGW, CMake and Ninja that come with CLion. This adds them to my user `PATH` (change the folder to match your CLion version):

  ```powershell
  $clion = "C:\Program Files\JetBrains\CLion 2026.1.1\bin"
  $userPath = [Environment]::GetEnvironmentVariable("Path", "User")
  [Environment]::SetEnvironmentVariable("Path", "$userPath;$clion\mingw\bin;$clion\cmake\win\x64\bin;$clion\ninja\win\x64", "User")
  ```

  MinGW has no AddressSanitizer, so on Windows `aoc.py` and `CMakeLists.txt` turn the sanitizers off with a warning. CI on Linux always has them on. To open the C code in CLion, right-click [`c/CMakeLists.txt`](c/CMakeLists.txt) and choose **Load CMake Project**. Each day then has its own run configuration. With a WSL toolchain in CLion, the sanitizers stay on.
- **Git**, and the **GitHub CLI** (`gh`) for `upload-examples`.

### Inputs

Everything that comes from a puzzle lives in `inputs/`, which is gitignored:

```text
inputs/day03/input.txt      my puzzle input
inputs/day03/example.txt    the example from the puzzle text
inputs/day03/example2.txt   only when part 2 has its own example
```

Advent of Code asks people not to publish puzzle text or inputs, and the examples are part of the puzzle text, so none of these files are committed. `python aoc.py lint files` (also run in CI) fails if one ever is. The expected example answers are only numbers, so they live in each day's test file. Tests whose example file is missing are skipped rather than failed.

### Commands

`aoc.py` finds the repository from its own location, so these work from any folder, in PowerShell, bash and CI:

```sh
python aoc.py new c 3             # create c/day03 from templates/ (never overwrites)
python aoc.py run c 3             # build if needed and print "Part 1: ..." and "Part 2: ..."
python aoc.py run c 3 --example   # the same, on example.txt
python aoc.py test                # both languages; or `test c`, or `test c 3`
python aoc.py lint                # everything CI lints; or `lint files|c|python`
python aoc.py upload-examples     # store the example files in the AOC_EXAMPLES secret
```

A new day's tests skip with "TODO: add expected example answers" until I replace `AOC_TODO` (C) or `None` (Python) with the answers, so adding a day never breaks CI. `aoc.py test` ends by saying how many tests skipped because an example file is missing.

### Running the examples in CI

CI never has `inputs/`, so the day tests skip there. `python aoc.py upload-examples` packs `inputs/*/example*.txt` into a base64-encoded `tar.gz` and stores it as the `AOC_EXAMPLES` Actions secret with `gh secret set`. It refuses if the result is over GitHub's 48 KB limit for a secret, and it never includes `input.txt`. When the secret exists, the C and Python jobs unpack it before running the tests. Without it, those tests skip and CI still passes.

## Style decisions

Where the Google style guides leave a choice open, this is what I chose. `.editorconfig` and the linters agree on each one.

- **C indentation:** 4 spaces. There is no Google C guide, so this follows `.editorconfig`.
- **C naming:** `snake_case` functions with an `aoc_` prefix for shared code, and `PascalCase` type names.
- **Python indentation:** 4 spaces, as in the published guide. Older copies of Google's pylintrc used 2, but the current one already says 4, so I left it unchanged and noted the check in [`pylintrc`](pylintrc).
- **Python line length:** 80 columns, from the Google guide, enforced by pylint and set in `.editorconfig`.
- **Python docstrings:** Google style, with pylint's bundled docparams extension reporting missing Args, Returns and Raises sections.
- **Python types:** every function has type hints, but no type checker runs in CI.
- **YAML indentation:** 2 spaces.
- **Markdown line breaks:** a blank line, never trailing spaces, because trailing whitespace is trimmed in every file.
- **Line endings:** LF everywhere, set in `.gitattributes` and checked by `aoc.py lint files`.
- **Examples:** gitignored like the inputs, because they come from the puzzle text. Only the expected answers are committed, in the tests.
