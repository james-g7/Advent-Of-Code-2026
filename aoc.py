"""Builds, runs, tests, lints and benchmarks my Advent of Code 2026 solutions.

One entry point for C, Go and Python, so the same commands work in
PowerShell, bash and CI. Run `python aoc.py --help` to list them.
"""

import argparse
import base64
import importlib
import importlib.util
import io
import os
import pathlib
import platform
import re
import shutil
import statistics
import subprocess
import sys
import tarfile
import time
from collections.abc import Callable
from typing import Any

ROOT = pathlib.Path(__file__).resolve().parent
INPUTS = ROOT / "inputs"
C_BUILD = ROOT / "c" / "build"
GO_DIR = ROOT / "go"
PYTHON_DIR = ROOT / "python"
LANGUAGES = ("c", "go", "python")
DAYS = range(1, 13)  # The 2026 calendar has 12 days.
BENCH_RUNS = 5  # Timed runs per benchmark, after one warm-up run.
SECRET_LIMIT = 48 * 1024  # GitHub's size limit for one secret, in bytes.
ON_WINDOWS = sys.platform == "win32"
EXE = ".exe" if ON_WINDOWS else ""  # Suffix of programs we build or call.
# The virtual environment from README.md, used for pylint when it exists.
VENV_PYTHON = ROOT / ".venv" / ("Scripts" if ON_WINDOWS else "bin") / (
    "python" + EXE)

# Tests in every language print "missing inputs/dayNN/example.txt" when they
# skip for that reason (C prints the full path).
MISSING_EXAMPLE = re.compile(r"missing .*inputs[/\\]day\d+[/\\]example\d*\.txt")
# A result line from `go test -bench`, such as
# "BenchmarkPart2Concurrent-16   100   12345678 ns/op".
GO_BENCHMARK = re.compile(
    r"^(BenchmarkPart\d(?:Concurrent)?)(?:-\d+)?\s+\d+\s+([\d.]+) ns/op",
    re.MULTILINE)
PUZZLE_FILE = re.compile(r"(^|/)(input|example\d*)\.txt$")


class AocError(Exception):
    """A problem to report in one line, without a traceback."""


def day_folder(day: int) -> str:
    """Names a day's folder.

    Args:
        day: The puzzle day.

    Returns:
        The folder name, such as "day07".
    """
    return f"day{day:02d}"


def require_day(lang: str, day: int) -> None:
    """Checks that a language already has a folder for the day.

    Args:
        lang: "c", "go" or "python".
        day: The puzzle day.

    Raises:
        AocError: If the folder does not exist.
    """
    if not (ROOT / lang / day_folder(day)).is_dir():
        raise AocError(f"{lang}/{day_folder(day)} does not exist. "
                       f"Create it with: python aoc.py new {lang} {day}")


def start(command: list[str], cwd: pathlib.Path,
          **options: Any) -> subprocess.Popen:
    """Starts a command, turning a missing program into a clear error.

    Args:
        command: The program and its arguments.
        cwd: The folder to run it in.
        **options: Passed on to subprocess.Popen.

    Returns:
        The running process.

    Raises:
        AocError: If the program is not on PATH.
    """
    if shutil.which(command[0]) is None:
        raise AocError(f"{command[0]} is not on PATH. See 'Prerequisites' in "
                       "README.md.")
    return subprocess.Popen(command, cwd=cwd, **options)


def run(command: list[str], cwd: pathlib.Path = ROOT) -> str:
    """Runs a command, echoing its output as it arrives.

    Args:
        command: The program and its arguments.
        cwd: The folder to run it in.

    Returns:
        Everything the command printed.

    Raises:
        AocError: If the command fails.
    """
    print("$", " ".join(command), flush=True)
    output = []
    with start(command, cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
               text=True, encoding="utf-8", errors="replace") as process:
        for line in process.stdout:
            print(line, end="", flush=True)
            output.append(line)
    if process.returncode != 0:
        raise AocError("failed: " + " ".join(command))
    return "".join(output)


def capture(command: list[str], cwd: pathlib.Path = ROOT) -> str:
    """Runs a command quietly.

    Args:
        command: The program and its arguments.
        cwd: The folder to run it in.

    Returns:
        The command's standard output, without surrounding whitespace.

    Raises:
        AocError: If the command fails; its output is printed first.
    """
    with start(command, cwd, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
               text=True, encoding="utf-8", errors="replace") as process:
        stdout, stderr = process.communicate()
    if process.returncode != 0:
        print(stdout + stderr)
        raise AocError("failed: " + " ".join(command))
    return stdout.strip()


def build_c(target: str | None = None) -> None:
    """Builds one C target, or all of them, configuring c/build/ if needed.

    Warnings are errors, so a clean build of everything is also C's lint.

    Args:
        target: A CMake target such as "day07", or None for everything.
    """
    if ON_WINDOWS:
        print("warning: MinGW has no AddressSanitizer, so sanitizers are off.")
    if not (C_BUILD / "CMakeCache.txt").exists():
        configure = ["cmake", "-S", "c", "-B", "c/build",
                     "-DCMAKE_BUILD_TYPE=Debug"]
        if shutil.which("ninja"):
            configure += ["-G", "Ninja"]
        if ON_WINDOWS:
            configure.append("-DAOC_SANITIZE=OFF")
        run(configure)
    command = ["cmake", "--build", "c/build", "--parallel"]
    if target:
        command += ["--target", target]
    run(command)


def cmd_new(args: argparse.Namespace) -> None:
    """Creates a day's files from templates/, refusing to overwrite any.

    Args:
        args: The parsed command line, with lang and day.

    Raises:
        AocError: If any of the files already exists.
    """
    folder = day_folder(args.day)
    target = ROOT / args.lang / folder
    templates = sorted((ROOT / "templates" / args.lang).iterdir())
    clashes = ", ".join(t.name for t in templates if (target / t.name).exists())
    if clashes:
        raise AocError(f"{args.lang}/{folder} already has {clashes}, so "
                       "nothing was created")
    target.mkdir(parents=True, exist_ok=True)
    for template in templates:
        text = template.read_text(encoding="utf-8")
        text = text.replace("{{DAY}}", f"{args.day:02d}")
        text = text.replace("{{DAY_NUMBER}}", str(args.day))
        (target / template.name).write_text(text, encoding="utf-8",
                                            newline="\n")
        print(f"created {args.lang}/{folder}/{template.name}")
    (INPUTS / folder).mkdir(parents=True, exist_ok=True)
    print(f"Save the puzzle input as inputs/{folder}/input.txt and the example"
          f" as inputs/{folder}/example.txt (both are gitignored).")


def cmd_run(args: argparse.Namespace) -> None:
    """Builds a day if needed and prints its answers.

    Args:
        args: The parsed command line, with lang, day and example.

    Raises:
        AocError: If the input file or the day's folder is missing.
    """
    folder = day_folder(args.day)
    name = "example.txt" if args.example else "input.txt"
    input_file = INPUTS / folder / name
    if not input_file.exists():
        raise AocError(f"missing inputs/{folder}/{name}. Save it there first.")
    require_day(args.lang, args.day)
    if args.lang == "c":
        build_c(folder)
        run([str(C_BUILD / "bin" / f"{folder}{EXE}"), str(input_file)])
    elif args.lang == "go":
        run(["go", "run", f"./{folder}", str(input_file)], GO_DIR)
    else:
        run([sys.executable, "-m", f"{folder}.solution", str(input_file)],
            PYTHON_DIR)


def test_command(lang: str,
                 day: int | None) -> tuple[list[str], pathlib.Path]:
    """Chooses the command that runs a language's tests.

    Each runner is verbose, so skip reasons appear in the output.

    Args:
        lang: "c", "go" or "python".
        day: Only test this day, or None for everything.

    Returns:
        The command, and the folder to run it in.
    """
    folder = day_folder(day) if day else None
    if lang == "c":
        command = ["ctest", "--test-dir", "c/build", "--output-on-failure",
                   "-V"]
        if folder:
            command += ["--tests-regex", f"^{folder}$"]
        return command, ROOT
    if lang == "go":
        # The race detector needs cgo, which needs a C compiler.
        race = capture(["go", "env", "CGO_ENABLED"], GO_DIR) == "1"
        if not race:
            print("note: cgo is off, so Go tests run without -race.")
        # -count=1 turns off Go's test cache, which can keep reporting a
        # skip after the missing example file has been added.
        command = ["go", "test", "-v", "-count=1"]
        command += ["-race"] if race else []
        return command + [f"./{folder}" if folder else "./..."], GO_DIR
    return [sys.executable, "-m", "unittest", "discover", "-v",
            "-s", folder or ".", "-t", ".", "-p", "*_test.py"], PYTHON_DIR


def cmd_test(args: argparse.Namespace) -> None:
    """Runs the tests and counts skips caused by missing example files.

    Args:
        args: The parsed command line, with optional lang and day.

    Raises:
        AocError: If any language's tests fail.
    """
    if args.day:
        require_day(args.lang, args.day)
    languages = [args.lang] if args.lang else list(LANGUAGES)
    failed = []
    missing_examples = 0
    for lang in languages:
        try:
            if lang == "c":
                build_c()
            output = run(*test_command(lang, args.day))
            missing_examples += len(MISSING_EXAMPLE.findall(output))
        except AocError as error:
            print(f"error: {error}")
            failed.append(lang)
    print(f"\n{missing_examples} test(s) skipped because an example file is"
          " missing.")
    if failed:
        raise AocError("tests failed for: " + ", ".join(failed))


def file_problems(name: str, data: bytes) -> list[str]:
    """Lists the ways one file breaks the encoding and whitespace rules.

    Args:
        name: The file's path relative to the repository root.
        data: The file's contents.

    Returns:
        One message per problem; empty if the file is fine.
    """
    try:
        text = data.decode("utf-8")
    except UnicodeDecodeError:
        return [f"{name}: not UTF-8"]
    problems = []
    if text.startswith("﻿"):
        problems.append(f"{name}: starts with a byte order mark")
    if "\r" in text:
        problems.append(f"{name}: has CR characters (use LF line endings)")
    if text and not text.endswith("\n"):
        problems.append(f"{name}: no newline at the end of the file")
    tabs_banned = name.endswith((".c", ".h", ".py"))
    for number, line in enumerate(text.split("\n"), start=1):
        if line.endswith((" ", "\t")):
            problems.append(f"{name}:{number}: trailing whitespace")
        if tabs_banned and "\t" in line:
            problems.append(f"{name}:{number}: tab character")
    return problems


def lint_files() -> None:
    """Checks that no puzzle files are tracked and that text files are tidy.

    Raises:
        AocError: If any file has a problem.
    """
    tracked = capture(["git", "ls-files"]).splitlines()
    problems = [f"{name}: puzzle files must not be committed"
                for name in tracked
                if name.startswith("inputs/") or PUZZLE_FILE.search(name)]
    # Untracked files count too, so problems are caught before a commit.
    candidates = capture(["git", "ls-files", "--cached", "--others",
                          "--exclude-standard"]).splitlines()
    for name in candidates:
        if (ROOT / name).is_file():
            problems += file_problems(name, (ROOT / name).read_bytes())
    for problem in problems:
        print(problem)
    if problems:
        raise AocError(f"{len(problems)} file problem(s)")
    print("Files are tidy, and no puzzle inputs are tracked.")


def lint_go() -> None:
    """Runs gofmt, go vet and golangci-lint, as CI does.

    Raises:
        AocError: If any of them reports a problem.
    """
    # Use the gofmt that belongs to the Go version in go.mod.
    goroot = capture(["go", "env", "GOROOT"], GO_DIR)
    gofmt = pathlib.Path(goroot, "bin", f"gofmt{EXE}")
    print("$ gofmt -l .", flush=True)
    unformatted = capture([str(gofmt), "-l", "."], GO_DIR)
    if unformatted:
        raise AocError(f"gofmt would change: {unformatted}")
    run(["go", "vet", "./..."], GO_DIR)
    run(["golangci-lint", "run", "./..."], GO_DIR)


def lint_python() -> None:
    """Runs pylint with Google's configuration, as CI does.

    If the Python running this script has no pylint, the repository's .venv
    is used instead, so it works without activating the environment first.

    Raises:
        AocError: If pylint is missing or reports a problem.
    """
    python = sys.executable
    if importlib.util.find_spec("pylint") is None:
        if not VENV_PYTHON.exists():
            raise AocError("pylint is not installed. Create .venv as in "
                           "'Prerequisites' in README.md.")
        python = str(VENV_PYTHON)
    run([python, "-m", "pylint", "--rcfile=pylintrc", "--recursive=y",
         "aoc.py", "python"])


LINTERS = {"files": lint_files, "c": build_c, "go": lint_go,
           "python": lint_python}


def cmd_lint(args: argparse.Namespace) -> None:
    """Runs one linter, or all of them, then reports any that failed.

    Args:
        args: The parsed command line, with an optional target.

    Raises:
        AocError: If any linter reports a problem.
    """
    targets = [args.target] if args.target else list(LINTERS)
    failed = []
    for target in targets:
        print(f"== lint {target}", flush=True)
        try:
            LINTERS[target]()
        except AocError as error:
            print(f"error: {error}")
            failed.append(target)
    if failed:
        raise AocError("lint failed for: " + ", ".join(failed))


def format_duration(nanoseconds: float) -> str:
    """Formats a duration to three significant figures.

    Args:
        nanoseconds: The duration.

    Returns:
        The duration in the largest fitting unit, such as "12.3 ms".
    """
    for unit, size in (("s", 1e9), ("ms", 1e6), ("µs", 1e3)):
        if nanoseconds >= size:
            return f"{nanoseconds / size:.3g} {unit}"
    return f"{nanoseconds:.3g} ns"


def go_benchmarks(folder: str) -> tuple[dict[str, list[float]], str]:
    """Runs a day's Go benchmarks (BenchmarkPart1, BenchmarkPart2Concurrent...).

    Args:
        folder: The day's folder name, such as "day07".

    Returns:
        The ns/op samples for each benchmark in run order, and the CPU name
        that `go test` reports.
    """
    command = ["go", "test", "-run", "^$", "-bench", "^BenchmarkPart",
               "-count", str(BENCH_RUNS + 1), f"./{folder}"]
    print("$", " ".join(command), flush=True)
    output = capture(command, GO_DIR)
    samples = {}
    for name, nanoseconds in GO_BENCHMARK.findall(output):
        samples.setdefault(name, []).append(float(nanoseconds))
    cpu = re.search(r"^cpu: (.+)$", output, re.MULTILINE)
    return samples, cpu.group(1).strip() if cpu else platform.processor()


def time_python(folder: str, part: str, text: str) -> float:
    """Times one Python part in-process, so start-up is not counted.

    Args:
        folder: The day's folder name, such as "day07".
        part: "1" or "2".
        text: The puzzle input.

    Returns:
        The median time in ns of BENCH_RUNS runs after one warm-up run.
    """
    module = importlib.import_module(f"{folder}.solution")
    solve = getattr(module, f"part{part}")
    solve(text)
    samples = []
    for _ in range(BENCH_RUNS):
        start_time = time.perf_counter_ns()
        solve(text)
        samples.append(time.perf_counter_ns() - start_time)
    return statistics.median(samples)


def cmd_bench(args: argparse.Namespace) -> None:
    """Times Python, sequential Go and concurrent Go on the real input.

    Args:
        args: The parsed command line, with day.

    Raises:
        AocError: If the input, a folder or the Go benchmarks are missing.
    """
    folder = day_folder(args.day)
    input_file = INPUTS / folder / "input.txt"
    if not input_file.exists():
        raise AocError(f"missing inputs/{folder}/input.txt")
    require_day("go", args.day)
    require_day("python", args.day)

    samples, cpu = go_benchmarks(folder)
    parts = [part for part in "12"
             if f"BenchmarkPart{part}" in samples
             and f"BenchmarkPart{part}Concurrent" in samples]
    if not parts:
        raise AocError(f"go/{folder} needs BenchmarkPartN and "
                       "BenchmarkPartNConcurrent (see README.md)")

    sys.path.insert(0, str(PYTHON_DIR))
    text = input_file.read_text(encoding="utf-8")
    print("\nRow for the Benchmarks table in README.md:\n")
    for part in parts:
        python = time_python(folder, part, text)
        # The first sample of each Go benchmark is its warm-up run.
        sequential = statistics.median(samples[f"BenchmarkPart{part}"][1:])
        concurrent = statistics.median(
            samples[f"BenchmarkPart{part}Concurrent"][1:])
        print(f"| {args.day} | {format_duration(python)} "
              f"| {format_duration(sequential)} "
              f"| {format_duration(concurrent)} "
              f"| {sequential / concurrent:.2f}x | Part {part} |")
    print(f"\nCPU: {cpu} ({os.cpu_count()} logical cores)")
    print(f"OS: {platform.platform()}")
    go_version = capture(["go", "env", "GOVERSION"], GO_DIR)
    print(f"Go: {go_version}, Python: {platform.python_version()}")
    print(f"Each time is the median of {BENCH_RUNS} runs after a warm-up run.")


def anonymise(info: tarfile.TarInfo) -> tarfile.TarInfo:
    """Leaves my username and file times out of an archive entry.

    Args:
        info: The entry about to be added.

    Returns:
        The same entry, changed in place.
    """
    info.uid = 0
    info.gid = 0
    info.uname = ""
    info.gname = ""
    info.mtime = 0
    return info


def cmd_upload_examples(args: argparse.Namespace) -> None:
    """Packs inputs/*/example*.txt into the AOC_EXAMPLES repository secret.

    Args:
        args: The parsed command line (unused).

    Raises:
        AocError: If there are no examples or they are too big for a secret.
    """
    del args  # Unused: the command takes no options.
    files = sorted(INPUTS.glob("day*/example*.txt"))
    if not files:
        raise AocError("no example files found in inputs/dayNN/")
    buffer = io.BytesIO()
    with tarfile.open(fileobj=buffer, mode="w:gz") as archive:
        for file in files:
            archive.add(file, arcname=file.relative_to(ROOT).as_posix(),
                        filter=anonymise)
    encoded = base64.b64encode(buffer.getvalue()).decode("ascii")
    if len(encoded) > SECRET_LIMIT:
        raise AocError(f"the examples encode to {len(encoded)} bytes, over "
                       f"GitHub's {SECRET_LIMIT}-byte limit for a secret")
    print(f"Uploading {len(files)} example file(s), {len(encoded)} bytes.")
    with start(["gh", "secret", "set", "AOC_EXAMPLES"], ROOT,
               stdin=subprocess.PIPE, text=True) as process:
        process.communicate(encoded)
    if process.returncode != 0:
        raise AocError("gh secret set failed")


def parse_args(argv: list[str]) -> argparse.Namespace:
    """Parses the command line.

    Args:
        argv: The arguments after the program name.

    Returns:
        The options, with the chosen command's function as handler.
    """
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    commands = parser.add_subparsers(dest="command", required=True)

    def add_command(name: str, handler: Callable[[argparse.Namespace], None],
                    help_text: str) -> argparse.ArgumentParser:
        """Adds a subcommand.

        Args:
            name: The command's name.
            handler: The function that runs it.
            help_text: One line for --help.

        Returns:
            The subcommand's parser, ready for its arguments.
        """
        command = commands.add_parser(name, help=help_text)
        command.set_defaults(handler=handler)
        return command

    day_options = {"type": int, "choices": DAYS, "metavar": "day"}
    new = add_command("new", cmd_new, "create a day's files from templates/")
    new.add_argument("lang", choices=LANGUAGES)
    new.add_argument("day", **day_options)

    run_day = add_command("run", cmd_run, "print a day's answers")
    run_day.add_argument("lang", choices=LANGUAGES)
    run_day.add_argument("day", **day_options)
    run_day.add_argument("--example", action="store_true",
                         help="use example.txt instead of input.txt")

    test = add_command("test", cmd_test, "build and run the tests")
    test.add_argument("lang", nargs="?", choices=LANGUAGES)
    test.add_argument("day", nargs="?", **day_options)

    lint = add_command("lint", cmd_lint, "run the checks CI runs")
    lint.add_argument("target", nargs="?", choices=tuple(LINTERS),
                      help="'files' is the built-in file check")

    bench = add_command("bench", cmd_bench,
                        "time Python and Go on a day's real input")
    bench.add_argument("day", **day_options)

    add_command("upload-examples", cmd_upload_examples,
                "store the example files in the AOC_EXAMPLES secret")
    return parser.parse_args(argv)


def main(argv: list[str]) -> int:
    """Runs one command.

    Args:
        argv: The arguments after the program name.

    Returns:
        The process exit code.
    """
    args = parse_args(argv)
    try:
        args.handler(args)
    except AocError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
