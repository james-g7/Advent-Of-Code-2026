"""Checks day {{DAY_NUMBER}} against the example answers from the puzzle."""

import unittest

from day{{DAY}} import solution
from shared import inputs

# TODO: Replace None with the expected answers for the example. If part 2 has
# its own example, change its file name below to example2.txt.
EXPECTED_PART1: int | None = None
EXPECTED_PART2: int | None = None


class SolutionTest(unittest.TestCase):

    def test_part1_example(self) -> None:
        if EXPECTED_PART1 is None:
            self.skipTest("TODO: add expected example answers")
        text = inputs.read_or_skip(self, solution.DAY, "example.txt")
        self.assertEqual(solution.part1(text), EXPECTED_PART1)

    def test_part2_example(self) -> None:
        if EXPECTED_PART2 is None:
            self.skipTest("TODO: add expected example answers")
        text = inputs.read_or_skip(self, solution.DAY, "example.txt")
        self.assertEqual(solution.part2(text), EXPECTED_PART2)


if __name__ == "__main__":
    unittest.main()
