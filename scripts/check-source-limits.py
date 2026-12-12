#!/usr/bin/env python3
# SPDX-License-Identifier: MIT

"""Enforce source-file size and comment-density limits.

Every first-party C/C++ file must:

  * contain fewer than 500 total physical lines;
  * contain fewer than 5% comment lines, measured against total lines.

The SPDX licence line is excluded from the comment count because licence
identification is mandatory and would otherwise make short files impossible
to license. Everything else counts: whole-line comments, trailing comments and
individual lines of block comments.
"""

from __future__ import annotations

import argparse
import pathlib
import sys

SOURCE_SUFFIXES = {".h", ".hpp", ".c", ".cc", ".cpp"}
EXCLUDED_DIRECTORIES = {
    ".cache",
    ".git",
    "build",
    "licenses",
    "modules",
    "third_party",
}
MAX_TOTAL_LINES = 500
COMMENT_DENOMINATOR = 20
SPDX_MARKER = "SPDX-License-Identifier"


class FileStats:
    def __init__(self, total_lines: int, comment_lines: int) -> None:
        self.total_lines = total_lines
        self.comment_lines = comment_lines

    @property
    def too_long(self) -> bool:
        return self.total_lines >= MAX_TOTAL_LINES

    @property
    def too_many_comments(self) -> bool:
        return self.total_lines > 0 and self.comment_lines * COMMENT_DENOMINATOR >= self.total_lines


def count_comment_lines(lines: list[str]) -> int:
    state = "code"
    count = 0

    for line in lines:
        is_comment = state == "block"
        is_spdx = False
        index = 0

        while index < len(line):
            char = line[index]
            following = line[index + 1] if index + 1 < len(line) else ""

            if state == "code":
                if char == "/" and following == "/":
                    is_comment = True
                    is_spdx = SPDX_MARKER in line[index:]
                    index = len(line)
                elif char == "/" and following == "*":
                    is_comment = True
                    state = "block"
                    index += 2
                elif char == '"':
                    state = "string"
                    index += 1
                elif char == "'":
                    state = "char"
                    index += 1
                else:
                    index += 1
            elif state == "block":
                if char == "*" and following == "/":
                    state = "code"
                    index += 2
                else:
                    if SPDX_MARKER in line[index:]:
                        is_spdx = True
                    index += 1
            elif state == "string":
                if char == "\\":
                    index += 2
                else:
                    if char == '"':
                        state = "code"
                    index += 1
            else:
                if char == "\\":
                    index += 2
                else:
                    if char == "'":
                        state = "code"
                    index += 1

        if is_comment and not is_spdx:
            count += 1

    return count


def inspect(path: pathlib.Path) -> FileStats:
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    return FileStats(len(lines), count_comment_lines(lines))


def discover(root: pathlib.Path) -> list[pathlib.Path]:
    found: list[pathlib.Path] = []
    for candidate in sorted(root.rglob("*")):
        if not candidate.is_file() or candidate.suffix not in SOURCE_SUFFIXES:
            continue
        relative = candidate.relative_to(root)
        if any(part in EXCLUDED_DIRECTORIES for part in relative.parts[:-1]):
            continue
        found.append(candidate)
    return found


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="*", type=pathlib.Path)
    parser.add_argument("--root", type=pathlib.Path, default=pathlib.Path(__file__).resolve().parent.parent)
    parser.add_argument("--quiet", action="store_true")
    arguments = parser.parse_args(argv)

    root = arguments.root.resolve()
    paths = arguments.paths or discover(root)
    failures: list[str] = []

    for path in paths:
        stats = inspect(path)
        try:
            label = path.resolve().relative_to(root)
        except ValueError:
            label = path

        if stats.too_long:
            failures.append(f"{label}: {stats.total_lines} total lines (must be fewer than {MAX_TOTAL_LINES})")
        if stats.too_many_comments:
            share = 100.0 * stats.comment_lines / stats.total_lines
            failures.append(f"{label}: {stats.comment_lines}/{stats.total_lines} comment lines ({share:.1f}%, must be under 5%)")
        elif not arguments.quiet:
            share = 100.0 * stats.comment_lines / stats.total_lines if stats.total_lines else 0.0
            print(f"ok  {label}: {stats.total_lines} lines, {share:.1f}% comments")

    if failures:
        for failure in failures:
            print(f"FAIL {failure}", file=sys.stderr)
        return 1

    print(f"checked {len(paths)} file(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
