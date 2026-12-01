// Command day{{DAY}} prints the answers for day {{DAY_NUMBER}} of Advent of Code 2026.
//
// Usage:
//
//	go run ./day{{DAY}} [input file]
//
// With no argument it reads inputs/day{{DAY}}/input.txt.
package main

import (
	"flag"
	"fmt"
	"log"

	"github.com/james-g7/Advent-Of-Code-2026/go/internal/input"
)

const day = {{DAY_NUMBER}}

func main() {
	log.SetFlags(0)
	flag.Parse()

	path, err := inputPath()
	if err != nil {
		log.Fatal(err)
	}
	text, err := input.ReadFile(path)
	if err != nil {
		log.Fatal(err)
	}
	fmt.Printf("Part 1: %d\n", Part1(text))
	fmt.Printf("Part 2: %d\n", Part2(text))
}

// inputPath returns the file named on the command line, or this day's
// input.txt when there is none.
func inputPath() (string, error) {
	if flag.NArg() > 0 {
		return flag.Arg(0), nil
	}
	return input.Path(day, "input.txt")
}
