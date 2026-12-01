"""Day {{DAY_NUMBER}} of Advent of Code 2026.

Usage, from the python folder:

    python -m day{{DAY}}.solution [input file]

With no argument it reads inputs/day{{DAY}}/input.txt.
"""

import pathlib
import sys

from shared import inputs

DAY = {{DAY_NUMBER}}


def part1(text: str) -> int:
    """Solves part 1.

    Args:
        text: The whole puzzle input.

    Returns:
        The answer to part 1.
    """
    del text  # TODO: Remove this line once part 1 uses its input.
    return 0


def part2(text: str) -> int:
    """Solves part 2.

    Args:
        text: The whole puzzle input.

    Returns:
        The answer to part 2.
    """
    del text  # TODO: Remove this line once part 2 uses its input.
    return 0


def main(argv: list[str]) -> None:
    """Prints both answers for the input file named in argv.

    Args:
        argv: Command-line arguments after the program name. The first, if
            present, is the input file; otherwise this day's input.txt is used.
    """
    file_path = pathlib.Path(argv[0]) if argv else inputs.path(DAY, "input.txt")
    text = inputs.read(file_path)
    print(f"Part 1: {part1(text)}")
    print(f"Part 2: {part2(text)}")


if __name__ == "__main__":
    main(sys.argv[1:])
