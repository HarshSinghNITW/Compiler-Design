"""Explain GCC errors using rule-based lookup and pattern matching.
Project 71: Integrate with compiler diagnostics -> human-readable output.
Week 8: Lookup and pattern-based explanations. Transformer part to be added later.
"""

from __future__ import annotations
import json
import os
import re
from pathlib import Path


def load_rule_fallback(data_path: str = "data/errors_dataset.json") -> dict[str, str]:
    """Load (gcc_error_substring -> human_explanation) from JSON dataset."""
    path = Path(__file__).resolve().parent / data_path
    if not path.exists():
        return {}
    with open(path, "r", encoding="utf-8") as f:
        rows = json.load(f)
    mapping = {}
    for r in rows:
        raw = r["gcc_error"].strip().lower()
        key = raw.replace("error: ", "").strip()
        mapping[key] = r["human_explanation"]
    return mapping


def normalize_gcc_message(raw_line: str) -> str:
    """Extract the 'error: message' part for lookup."""
    m = re.search(r"error:\s*(.+)", raw_line, re.IGNORECASE)
    if m:
        return m.group(1).strip().lower()
    return raw_line.strip().lower()


def _normalize_quotes_for_lookup(msg: str) -> str:
    """
    Normalize some quoted identifiers to improve rule-map matching.
    We keep this conservative to avoid incorrect matches (e.g. 'printf' is special).
    """
    def repl(m: re.Match) -> str:
        inner = m.group(1)
        if inner.lower() == "printf":
            return f"'{inner}'"
        return "'<id>'"

    return re.sub(r"'([^']+)'", repl, msg)


def _pattern_explain(msg: str) -> str | None:
    """
    Lightweight pattern-based explanations.
    This is intentionally small/simple (good for viva) and covers common GCC wordings.
    """
    m = re.search(r"variable\s+'([^']+)'\s+set but not used", msg)
    if m:
        name = m.group(1)
        return (
            f"The variable '{name}' is declared and assigned a value, but never used afterward. "
            f"Either use the variable in your code or remove it if it's not needed."
        )

    m = re.search(r"'([^']+)'\s+undeclared\s+\(first use in this function\)", msg)
    if m:
        name = m.group(1)
        if name.lower() == "printf":
            return "printf is used but the compiler doesn't see its declaration. Add #include <stdio.h> at the top of the file."
        return (
            f"You used '{name}' before declaring it. Declare it first, e.g. int {name}; "
            "before using it."
        )

    m = re.search(r"stray\s+'([^']+)'\s+in program", msg)
    if m:
        ch = m.group(1)
        return (
            f"You typed an invalid character {repr(ch)}. Remove it or replace it with a valid C operator/symbol "
            "(like +, -, *, /, =, ;)."
        )

    if "expected '}' at end of input" in msg:
        return "The program is missing a closing brace '}'. Add '}' to match the opening '{'."
    if "expected declaration or statement at end of input" in msg:
        return "The program is missing a closing brace '}'. Add '}' at the end to match the opening '{' in a function or block."


    if "expected ')'" in msg:
        return "A closing parenthesis ')' is missing. Every '(' must have a matching ')' in conditions and function calls."

    if "expected ';' at end of declaration" in msg:
        return "Variable declarations must end with a semicolon. Add ';' after the variable name."
    if re.search(r"expected\s+';'\s+before\s+.+\s+token", msg):
        return "A semicolon ';' is missing before this part. Add ';' at the end of the previous statement."
    if "expected ';' before numeric constant" in msg:
        return "A semicolon ';' is missing (or an invalid symbol is in the expression). Check the previous statement and ensure operators are valid."

    if msg.startswith("expected ") and " before " in msg and ("'asm'" in msg or "'__attribute__'" in msg):
        return (
            "This usually happens when a declaration line is incomplete. Most commonly you forgot a ';' after a variable declaration, "
            "or you wrote a statement where the compiler expected a declaration."
        )

    return None


def rule_based_explain(raw_line: str, rule_map: dict[str, str]) -> str:
    """Match GCC line to a rule and return human explanation, or generic message."""
    key = normalize_gcc_message(raw_line)
    if not key:
        return "The compiler reported an error. Check the line and fix the syntax."

    pat = _pattern_explain(key)
    if pat:
        return pat

    norm_key = _normalize_quotes_for_lookup(key)
    for rule_key, explanation in rule_map.items():
        norm_rule = _normalize_quotes_for_lookup(rule_key)
        if norm_rule in norm_key or norm_key in norm_rule:
            return explanation
    return (
        "The compiler reported: \"" + key + "\". "
        "Fix the syntax or type as indicated (e.g. add semicolons, fix brackets, declare variables)."
    )


class Explainer:
    """Rule-based error explanation using JSON lookup and pattern matching."""

    def __init__(self, data_path: str = "data/errors_dataset.json"):
        self.rule_map = load_rule_fallback(data_path)

    def explain(self, gcc_error_line: str) -> str:
        """Explain a GCC error using rule-based lookup and pattern matching."""
        return rule_based_explain(gcc_error_line, self.rule_map)


def main():
    import sys
    explainer = Explainer()
    if len(sys.argv) > 1:
        line = " ".join(sys.argv[1:])
    else:
        line = "error: expected ';' before '}' token"
    print(explainer.explain(line))


if __name__ == "__main__":
    main()
