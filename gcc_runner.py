"""
GCC Runner - Collect compiler error messages from GCC.
Part of: Compiler Error Explanation Using NLP (Project 71).
Integrates with compiler diagnostics: run gcc, capture stderr.
"""

from __future__ import annotations
import subprocess
import re
import os


def run_gcc(source_path: str, extra_flags=None) -> tuple:
    """
    Run GCC on a C source file. Returns (stdout, stderr, returncode).
    """
    cmd = ["gcc", "-fsyntax-only", "-Wall", "-Wextra", source_path]
    if extra_flags:
        cmd = cmd[:2] + extra_flags + cmd[2:]
    result = subprocess.run(
        cmd,
        capture_output=True,
        text=True,
        timeout=10,
        cwd=os.path.dirname(os.path.abspath(source_path)) or ".",
    )
    return result.stdout, result.stderr, result.returncode


def parse_gcc_errors(stderr: str, source_path: str = "") -> list[dict]:
    """
    Parse GCC stderr into a list of error records.
    Each record: { "raw": full line, "file": file, "line": int or None, "message": message }
    """
    errors = []
    pattern = re.compile(
        r"^(?P<file>[^:]+):(?P<line>\d+):(?:(?P<col>\d+):)?\s*(?P<kind>error|warning):\s*(?P<message>.+)$",
        re.MULTILINE
    )
    for line in stderr.strip().split("\n"):
        line = line.strip()
        if not line:
            continue
        m = pattern.match(line)
        if m:
            errors.append({
                "raw": line,
                "file": m.group("file"),
                "line": int(m.group("line")),
                "col": int(m.group("col")) if m.group("col") else None,
                "kind": m.group("kind"),
                "message": m.group("message").strip(),
            })
        else:
            errors.append({"raw": line, "file": source_path, "line": None, "message": line, "kind": "info"})
    return errors


def collect_errors_from_file(source_path: str) -> list[dict]:
    """Run GCC on source_path and return parsed error list."""
    stdout, stderr, _ = run_gcc(source_path)
    return parse_gcc_errors(stderr, source_path)


if __name__ == "__main__":
    import sys
    if len(sys.argv) < 2:
        print("Usage: python gcc_runner.py <file.c>")
        sys.exit(1)
    _, stderr, code = run_gcc(sys.argv[1])
    print("STDERR (raw):")
    print(stderr)
    print("\nParsed errors:")
    for e in parse_gcc_errors(stderr, sys.argv[1]):
        print(e)
