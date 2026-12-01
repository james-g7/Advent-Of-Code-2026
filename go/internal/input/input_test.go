package input

import (
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func TestPathUsesTwoDigitDayFolder(t *testing.T) {
	got, err := Path(7, "example.txt")
	if err != nil {
		t.Fatalf("Path(7, %q) returned error: %v", "example.txt", err)
	}
	want := filepath.Join("inputs", "day07", "example.txt")
	if !strings.HasSuffix(got, want) {
		t.Errorf("Path(7, %q) = %q, want a path ending in %q", "example.txt", got, want)
	}
}

func TestReadFileConvertsWindowsLineEndings(t *testing.T) {
	path := filepath.Join(t.TempDir(), "input.txt")
	if err := os.WriteFile(path, []byte("12\r\n34\r\n"), 0o600); err != nil {
		t.Fatal(err)
	}

	got, err := ReadFile(path)
	if err != nil {
		t.Fatalf("ReadFile(%q) returned error: %v", path, err)
	}
	if want := "12\n34\n"; got != want {
		t.Errorf("ReadFile(%q) = %q, want %q", path, got, want)
	}
}

func TestReadOrSkipSkipsWhenFileIsMissing(t *testing.T) {
	// Run ReadOrSkip in a subtest, so its skip does not end this test.
	var skipped bool
	t.Run("missing file", func(t *testing.T) {
		defer func() { skipped = t.Skipped() }()
		ReadOrSkip(t, 99, "no-such-file.txt")
	})
	if !skipped {
		t.Error("ReadOrSkip(t, 99, \"no-such-file.txt\") did not skip the test")
	}
}
