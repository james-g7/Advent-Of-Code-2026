"""Finds and reads Advent of Code puzzle inputs.

Inputs are not committed, because Advent of Code asks people not to publish
them. They live in the repository's inputs folder, one folder per day:

    inputs/day07/input.txt     my puzzle input
    inputs/day07/example.txt   the example from the puzzle text
    inputs/day07/example2.txt  a second example, when part 2 has its own
"""

import pathlib
import unittest

# This file is python/shared/inputs.py, so the repository root is two folders
# above its own.
REPO_ROOT = pathlib.Path(__file__).resolve().parents[2]
INPUTS_DIR = REPO_ROOT / "inputs"


def day_folder(day: int) -> str:
    """Names a day's folder.

    Args:
        day: The puzzle day.

    Returns:
        The folder name, such as "day07".
    """
    return f"day{day:02d}"


def path(day: int, name: str) -> pathlib.Path:
    """Returns the path of a file in a day's input folder.

    Args:
        day: The puzzle day.
        name: The file name, such as "input.txt" or "example.txt".

    Returns:
        The path. The file does not have to exist.
    """
    return INPUTS_DIR / day_folder(day) / name


def read(file_path: pathlib.Path) -> str:
    """Reads a text file, converting Windows line endings to "\\n".

    Args:
        file_path: The file to read.

    Returns:
        The file's contents.

    Raises:
        FileNotFoundError: If the file does not exist.
    """
    # Text mode with the default newline=None turns "\r\n" into "\n".
    return file_path.read_text(encoding="utf-8")


def read_or_skip(test: unittest.TestCase, day: int, name: str) -> str:
    """Reads a file from a day's input folder, or skips the test without it.

    Inputs are gitignored, so CI only has the examples when the AOC_EXAMPLES
    secret is set, and never has my real input. A missing file is therefore a
    reason to skip, not to fail.

    Args:
        test: The running test, which is skipped if the file is missing.
        day: The puzzle day.
        name: The file name, such as "example.txt".

    Returns:
        The file's contents.

    Raises:
        unittest.SkipTest: If the file does not exist.
    """
    file_path = path(day, name)
    if not file_path.exists():
        test.skipTest(f"missing inputs/{day_folder(day)}/{name}")
    return read(file_path)
