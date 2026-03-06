"""
Main integration: Collect GCC error messages -> NLP model -> human-readable explanations.
Project 71: Compiler Error Explanation Using NLP.
Usage: python run_compiler_explain.py <file.c>
"""

from __future__ import annotations
import sys
from pathlib import Path

# Add project root
sys.path.insert(0, str(Path(__file__).resolve().parent))

from gcc_runner import run_gcc, parse_gcc_errors
from explain import Explainer


def main():
    if len(sys.argv) < 2:
        print("Usage: python run_compiler_explain.py <file.c>")
        print("Runs GCC on the file, collects errors, and prints human-readable explanations.")
        sys.exit(1)

    source_path = sys.argv[1]
    if not Path(source_path).exists():
        print(f"Error: File not found: {source_path}")
        sys.exit(1)

    stdout, stderr, returncode = run_gcc(source_path)
    errors = parse_gcc_errors(stderr, source_path)

    if returncode == 0 and not any(e.get("kind") == "error" for e in errors):
        print("No errors. Compilation (syntax check) passed.")
        return 0

    explainer = Explainer()
    print("--- GCC reported the following. Human-readable explanations:\n")
    for err in errors:
        raw = err.get("raw", "")
        kind = err.get("kind", "error")
        line_no = err.get("line")
        file_name = err.get("file", source_path)

        if kind not in ("error", "warning"):
            print(raw)
            continue

        explanation = explainer.explain(raw)
        location = f"Line {line_no}" if line_no is not None else "Location unknown"
        if file_name:
            location = f"{file_name}:{location}"

        print(f"{location}:")
        print(f"  GCC: {raw}")
        print(f"  Explanation: {explanation}")
        print()

    return 1


if __name__ == "__main__":
    sys.exit(main())
