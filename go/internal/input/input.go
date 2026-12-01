// Package input finds and reads Advent of Code puzzle inputs.
//
// Inputs are not committed, because Advent of Code asks people not to publish
// them. They live in the repository's inputs folder, one folder per day:
//
//	inputs/day07/input.txt     my puzzle input
//	inputs/day07/example.txt   the example from the puzzle text
//	inputs/day07/example2.txt  a second example, when part 2 has its own
package input

import (
	"errors"
	"fmt"
	"io/fs"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

// Path returns the path of the named file in a day's input folder, for
// example Path(7, "example.txt"). The file does not have to exist.
func Path(day int, name string) (string, error) {
	root, err := repoRoot()
	if err != nil {
		return "", err
	}
	return filepath.Join(root, "inputs", dayFolder(day), name), nil
}

// ReadFile returns the contents of a file with Windows line endings converted
// to "\n", so solutions see the same text on every platform.
func ReadFile(path string) (string, error) {
	data, err := os.ReadFile(path)
	if err != nil {
		return "", err
	}
	return strings.ReplaceAll(string(data), "\r\n", "\n"), nil
}

// ReadOrSkip reads the named file from a day's input folder for a test or
// benchmark. If the file does not exist, it skips the test instead of failing
// it, because inputs are gitignored: CI only has the examples when the
// AOC_EXAMPLES secret is set, and never has my real input.
func ReadOrSkip(tb testing.TB, day int, name string) string {
	tb.Helper()
	path, err := Path(day, name)
	if err != nil {
		tb.Fatal(err)
	}
	text, err := ReadFile(path)
	if errors.Is(err, fs.ErrNotExist) {
		tb.Skipf("missing inputs/%s/%s", dayFolder(day), name)
	}
	if err != nil {
		tb.Fatal(err)
	}
	return text
}

func dayFolder(day int) string {
	return fmt.Sprintf("day%02d", day)
}

// repoRoot finds the repository root by walking up from the working directory
// to the folder that holds aoc.py. Tests run in their package's folder and
// aoc.py runs programs from go/, so both find it.
func repoRoot() (string, error) {
	dir, err := os.Getwd()
	if err != nil {
		return "", err
	}
	for {
		if _, err := os.Stat(filepath.Join(dir, "aoc.py")); err == nil {
			return dir, nil
		}
		parent := filepath.Dir(dir)
		if parent == dir {
			return "", errors.New("cannot find the repository root (the folder holding aoc.py)")
		}
		dir = parent
	}
}
