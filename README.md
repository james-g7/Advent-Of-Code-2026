# Advent of Code 2026

[![CI](https://github.com/james-g7/Advent-Of-Code-2026/actions/workflows/ci.yml/badge.svg)](https://github.com/james-g7/Advent-Of-Code-2026/actions/workflows/ci.yml)

My own solutions to [Advent of Code 2026](https://adventofcode.com/2026), written in C, Go and Python.

## At a glance

- **C, then Go, with Python for prototyping.** I do the early days in C as practice for my Systems 2 module, then switch to Go. On the hardest days I work out the approach in Python first.
- **Concurrent Go, measured.** For a few suitable days I write a concurrent Go solution and benchmark it against sequential Go and my Python version (see [Benchmarks](#benchmarks)).
- **CI on every push.** C99 builds with gcc and clang, warnings as errors and AddressSanitizer on. Go is checked with gofmt, go vet, golangci-lint and the race detector. Python is linted with Google's pylintrc.
- **One script for everything.** [`aoc.py`](aoc.py) builds, runs, tests, lints and benchmarks every language the same way on my machine and in CI. Puzzle inputs are never committed.

## Why these languages

**C.** My Systems 2 module uses C, so the early days are practice in managing memory myself and building the data structures I need. The shared utilities in [`c/common`](c/common) (a dynamic array, a hash map and input reading) are written in standard C99 and tested under AddressSanitizer in CI.

**Go.** Go has goroutines, a race detector and benchmarking built into its standard tools. That makes it a good fit for writing a concurrent version of a solution next to a sequential one and measuring whether the concurrency pays off.

**Python.** On the hardest days I work out the approach in Python first, because it is quick to experiment in. The Python version then doubles as a baseline in the benchmarks.

## Progress

| Day | Language | Stars | Notes                           |
|----:|----------|-------|---------------------------------|
| 1 | C        | 1     | Basic implementation for part 1 |
| 2 |          |       |                                 |
| 3 |          |       |                                 |
| 4 |          |       |                                 |
| 5 |          |       |                                 |
| 6 |          |       |                                 |
| 7 |          |       |                                 |
| 8 |          |       |                                 |
| 9 |          |       |                                 |
| 10 |          |       |                                 |
| 11 |          |       |                                 |
| 12 |          |       |                                 |

## Benchmarks

| Day | Python | Go (sequential) | Go (concurrent) | Speed-up (sequential ÷ concurrent) | Notes |
|----:|-------:|----------------:|----------------:|-----------------------------------:|-------|

How I measured: on ____ (CPU, cores) running ____ (OS), with Go ____ and Python ____, using `python aoc.py bench <day>`. Each time is the median of five runs after a warm-up run and covers only the solving function, not start-up or reading the input.

## Write-ups

None yet.

<!--
Template for a write-up. Copy it above this comment and fill it in.

### Day N: short title in my own words

**The problem.** What the puzzle asks, in my own words (never quoted).

**My approach.** How I solved it, and why I chose that approach.

**Complexity.** Time and memory, in terms of the size of the input.

**What I learned.** Something new about the language, an algorithm or myself.

**Code:** [C](c/dayNN) | [Go](go/dayNN) | [Python](python/dayNN)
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

- **Go 1.27.4**, the version in [`go/go.mod`](go/go.mod). Go 1.21 or later downloads it automatically the first time it runs in `go/`.
- **[golangci-lint v2.15.0](https://github.com/golangci/golangci-lint/releases/tag/v2.15.0)**, the version CI pins, on `PATH`.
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
python aoc.py new go 3            # create go/day03 from templates/ (never overwrites)
python aoc.py run go 3            # build if needed and print "Part 1: ..." and "Part 2: ..."
python aoc.py run go 3 --example  # the same, on example.txt
python aoc.py test                # every language; or `test go`, or `test go 3`
python aoc.py lint                # everything CI lints; or `lint files|c|go|python`
python aoc.py bench 3             # time Python, sequential Go and concurrent Go
python aoc.py upload-examples     # store the example files in the AOC_EXAMPLES secret
```

A new day's tests skip with "TODO: add expected example answers" until I replace `AOC_TODO` (C), `todo` (Go) or `None` (Python) with the answers, so adding a day never breaks CI. `aoc.py test` ends by saying how many tests skipped because an example file is missing.

### Running the examples in CI

CI never has `inputs/`, so the day tests skip there. `python aoc.py upload-examples` packs `inputs/*/example*.txt` into a base64-encoded `tar.gz` and stores it as the `AOC_EXAMPLES` Actions secret with `gh secret set`. It refuses if the result is over GitHub's 48 KB limit for a secret, and it never includes `input.txt`. When the secret exists, the C, Go and Python jobs unpack it before running the tests. Without it, those tests skip and CI still passes.

### Adding a concurrent Go day

I keep both versions side by side in the day's package, for example `Part2` and `Part2Concurrent`. The test file then gets a test that both return the same answer on the example and, when it is present, on my real input, plus one benchmark for each:

```go
func TestPart2ConcurrentMatchesPart2(t *testing.T) {
	for _, file := range []string{"example.txt", "input.txt"} {
		t.Run(file, func(t *testing.T) {
			text := input.ReadOrSkip(t, day, file)
			if got, want := Part2Concurrent(text), Part2(text); got != want {
				t.Errorf("Part2Concurrent(%s) = %d, want %d (the answer from Part2)", file, got, want)
			}
		})
	}
}

func BenchmarkPart2(b *testing.B) {
	text := input.ReadOrSkip(b, day, "input.txt")
	for b.Loop() { // Only the loop is timed, not reading the input.
		Part2(text)
	}
}

// BenchmarkPart2Concurrent is the same, calling Part2Concurrent.
```

`python aoc.py bench <day>` looks for a `BenchmarkPartN` and `BenchmarkPartNConcurrent` pair. It runs them six times, drops the first run as a warm-up and takes the median ns/op. It times Python's `partN` in-process in the same way, then prints a row for the table above along with the CPU, core count, OS and versions. It never edits this file.

## Style decisions

Where the Google style guides leave a choice open, this is what I chose. `.editorconfig` and the linters agree on each one.

- **C indentation:** 4 spaces. There is no Google C guide, so this follows `.editorconfig`.
- **C naming:** `snake_case` functions with an `aoc_` prefix for shared code, and `PascalCase` type names.
- **Python indentation:** 4 spaces, as in the published guide. Older copies of Google's pylintrc used 2, but the current one already says 4, so I left it unchanged and noted the check in [`pylintrc`](pylintrc).
- **Python line length:** 80 columns, from the Google guide, enforced by pylint and set in `.editorconfig`.
- **Python docstrings:** Google style, with pylint's bundled docparams extension reporting missing Args, Returns and Raises sections.
- **Python types:** every function has type hints, but no type checker runs in CI.
- **Go line length:** no limit, because the Google Go guide sets none, so golangci-lint's `lll` is not enabled.
- **Go imports:** two groups, the standard library and then everything else, as in the Google Go guide, so goimports has no `local-prefixes`.
- **YAML indentation:** 2 spaces.
- **Markdown line breaks:** a blank line, never trailing spaces, because trailing whitespace is trimmed in every file.
- **Line endings:** LF everywhere, set in `.gitattributes` and checked by `aoc.py lint files`.
- **Examples:** gitignored like the inputs, because they come from the puzzle text. Only the expected answers are committed, in the tests.
