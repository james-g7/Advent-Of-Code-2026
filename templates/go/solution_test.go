package main

import (
	"math"
	"testing"

	"github.com/james-g7/Advent-Of-Code-2026/go/internal/input"
)

// todo marks an expected answer that has not been filled in yet.
const todo = math.MinInt

func TestExamples(t *testing.T) {
	// TODO: Replace todo with the expected answers for the example. If part 2
	// has its own example, change its file to example2.txt.
	tests := []struct {
		name  string
		solve func(string) int
		file  string
		want  int
	}{
		{name: "Part1", solve: Part1, file: "example.txt", want: todo},
		{name: "Part2", solve: Part2, file: "example.txt", want: todo},
	}
	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			if tc.want == todo {
				t.Skip("TODO: add expected example answers")
			}
			text := input.ReadOrSkip(t, day, tc.file)
			if got := tc.solve(text); got != tc.want {
				t.Errorf("%s(%s) = %d, want %d", tc.name, tc.file, got, tc.want)
			}
		})
	}
}
