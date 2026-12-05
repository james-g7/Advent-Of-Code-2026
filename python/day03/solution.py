"""Day 3 of Advent of Code 2026.

Usage, from the python folder:

    python -m day03.solution [input file]

With no argument it reads inputs/day03/input.txt.
"""

import pathlib
import sys

from shared import inputs

DAY = 3


def squares_a(x: int, y: int, board_side: int, text: str) -> int:
    total = 0
    for i in range(x + 1, board_side):
        if text[i] == '#':
            if text[y + (board_side + 1)  * (i-x)] == text[y + (board_side + 1)  * (i-x) + x] == '#':
                total = total + 1
    return total



def part1(text: str) -> int:
    """Solves part 1.

    Args:
        text: The whole puzzle input.

    Returns:
        The answer to part 1.
    """
    side_len = 0;
    for i in range(len(text)):
        if (text[i] == '\n'):
            break
        else:
            side_len = side_len + 1

    total = 0
    for pos in range(1, len(text) - side_len - 1):
        if (pos % (side_len + 1) == side_len) or (pos % (side_len + 1) == 0):
            continue
        index = pos - 1
        if text[index] == '#':
            max_top_row = (index//(side_len+1))*(side_len+1)+side_len-1
            for j in range(index + 1, max_top_row+1):
                if text[j] == '#':
                    bottom_row = (j - index) * (side_len + 1)
                    bottom_left = index + bottom_row
                    bottom_right = j + bottom_row
                    if bottom_right >= ((side_len+1)*side_len)-1 or bottom_left >= ((side_len+1)*side_len):
                        continue
                    if text[bottom_left] == text[bottom_right] == '#':
                        total = total + 1
    return total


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
