"""Tests for the shared input helpers."""

import pathlib
import tempfile
import unittest
from unittest import mock

from shared import inputs


class InputsTest(unittest.TestCase):

    def setUp(self) -> None:
        super().setUp()
        temp_dir = tempfile.TemporaryDirectory()
        self.addCleanup(temp_dir.cleanup)
        self.temp_path = pathlib.Path(temp_dir.name)

    def test_path_uses_two_digit_day_folder(self) -> None:
        self.assertEqual(
            inputs.path(7, "example.txt"),
            inputs.INPUTS_DIR / "day07" / "example.txt",
        )

    def test_read_converts_windows_line_endings(self) -> None:
        file_path = self.temp_path / "input.txt"
        file_path.write_bytes(b"12\r\n34\r\n")
        self.assertEqual(inputs.read(file_path), "12\n34\n")

    def test_read_or_skip_returns_contents_when_present(self) -> None:
        (self.temp_path / "day07").mkdir()
        (self.temp_path / "day07" / "example.txt").write_text(
            "abc\n", encoding="utf-8")
        with mock.patch.object(inputs, "INPUTS_DIR", self.temp_path):
            self.assertEqual(inputs.read_or_skip(self, 7, "example.txt"),
                             "abc\n")

    def test_read_or_skip_skips_when_missing(self) -> None:
        with mock.patch.object(inputs, "INPUTS_DIR", self.temp_path):
            with self.assertRaisesRegex(unittest.SkipTest,
                                        "missing inputs/day07/example.txt"):
                inputs.read_or_skip(self, 7, "example.txt")


if __name__ == "__main__":
    unittest.main()
