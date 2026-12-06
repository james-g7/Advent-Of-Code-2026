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
    grid_width = 0;
    for i in range(len(text)):
        if (text[i] == '\n'):
            break
        else:
            grid_width = grid_width + 1

    total = 0
    max_grid_index = (grid_width + 1) * grid_width - 2
    for pos in range(1, max_grid_index + 1 + 1):
        x = pos % (grid_width + 1)
        # Can skip the last row (0) as it will be `\n` and the second last `grid_width` as the top left corner can't be in the last valid row
        if (x == grid_width) or (x == 0):
            continue
        index = pos - 1 # Convert back to the actual indexes
        if text[index] == '#':
            top_left = index
            max_top_row = (index//(grid_width+1))*(grid_width+1)+grid_width-1 # Last valid square on row
            for j in range(index + 1, max_top_row+1):
                if text[j] == '#':
                    top_right = j
                    side_len = (j-index) + 1
                    bottom_row = (side_len - 1) * (grid_width + 1)
                    bottom_left = index + bottom_row
                    bottom_right = j + bottom_row
                    if bottom_left > max_grid_index or bottom_right > max_grid_index:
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
