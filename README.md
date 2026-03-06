# NLP-Based Human-Readable Compiler Error Explanation Module

## Note (important)

This repository currently contains **two approaches**:

- **C++ mini front-end (lexer/parser/AST)**: the files `lexer.*`, `parser.*`, `ast.h`, `error_handler.*`, and `main.cpp` describe a classic compiler-design front-end for a small C subset.
- **Project 71 (GCC diagnostics + NLP explanations)**: the **actual “Compiler Error Explanation Using NLP”** deliverable uses **GCC error messages** and explains them using the Python pipeline described in `README_NLP.md`.

If your assignment is **Project 71** (“use GCC errors, train NLP model, integrate with diagnostics”), follow **`README_NLP.md`**.

A mini compiler front-end for a **C language subset**. It performs lexical analysis, syntax parsing, builds a simple AST, and converts compiler errors into **human-readable English explanations**.

**Constraints:** C++ only, no Python/ML, modular front-end, g++ C++17, no parser generators.

---

## Build

```bash
g++ -std=c++17 main.cpp lexer.cpp parser.cpp error_handler.cpp -o compiler
```

**Windows (e.g. MinGW):**
```cmd
g++ -std=c++17 main.cpp lexer.cpp parser.cpp error_handler.cpp -o compiler.exe
```

---

## Run

```bash
./compiler input.c
```

(On Windows: `compiler.exe input.c`)

---

## Project Structure

| File | Phase | Role |
|------|--------|------|
| `main.cpp` | Driver | Reads file, runs lexer → parser, exits with code |
| `lexer.h` / `lexer.cpp` | Week 6 | Token types, scanning, line tracking, lexical errors |
| `parser.h` / `parser.cpp` | Week 7 | Recursive descent parser, AST construction |
| `ast.h` | Week 7 | AST node definitions (Program, Declaration, Assignment, etc.) |
| `error_handler.h` / `error_handler.cpp` | Week 8 | Error codes → English messages |

---

## Architecture Overview

```
  input.c
     │
     ▼
┌─────────┐    tokens     ┌─────────┐    AST      ┌──────────────────┐
│  LEXER  │ ────────────► │ PARSER  │ ──────────► │ (future: codegen) │
│ (Week 6)│               │ (Week 7)│             └──────────────────┘
└────┬────┘               └────┬────┘
     │                         │
     │  lexical errors         │  syntax errors
     ▼                         ▼
┌─────────────────────────────────────────────────┐
│           ERROR_HANDLER (Week 8)                 │
│  ErrorType + context → human-readable English    │
└─────────────────────────────────────────────────┘
```

1. **Lexer:** Scans source character-by-character, produces tokens (KEYWORD, IDENTIFIER, NUMBER, OPERATOR, DELIMITER), tracks line numbers. On invalid identifier, unknown symbol, or bad number, it reports a lexical error and uses the error handler for the message.
2. **Parser:** Consumes the token stream with a recursive descent, builds an AST (Program → declarations + statements). On missing `;`, unmatched `{}` or `()`, or unexpected token, it reports a syntax error via the error handler.
3. **Error handler:** Central place for error codes (enum) and English explanation strings. Both lexer and parser call `printError(line, ErrorType, context)` so all messages are human-friendly.

---

## Grammar (Week 5 – LL / recursive descent friendly)

- **Program** → `int main ( ) {` Block `}`
- **Block** → ( Declaration | Statement )*
- **Declaration** → `int` IDENTIFIER `;`
- **Statement** → Assignment | IfStatement | WhileStatement | PrintfStatement
- **Assignment** → IDENTIFIER `=` Expression `;`
- **IfStatement** → `if (` Expression `) {` Block `}`
- **WhileStatement** → `while (` Expression `) {` Block `}`
- **PrintfStatement** → `printf ( "string" ) ;`
- **Expression** → Term ( (`+`|`-`) Term )*   and comparison ops in conditions
- **Term** → Factor ( `*` | `/` Factor )*
- **Factor** → NUMBER | IDENTIFIER | `(` Expression `)`

---

## Sample Input (valid)

**input.c:**
```c
int main() {
    int a;
    int b;
    a = 5;
    b = a + 10;
    if (a < b) {
        printf("a is less than b");
    }
    while (a < 10) {
        a = a + 1;
    }
}
```

**Output:**
```
No errors. Parsing successful.
```

---

## Sample Error Inputs and Human-Readable Output

### 1. Missing semicolon (`input_error_semicolon.c`)

**Input:**
```c
int main() {
    int a
    a = 5;
}
```

**Output:**
```
Line 2:
Every statement in C must end with a semicolon. Add ';' at the end of this line.
C requires ';' at the end of every statement.

Syntax analysis found errors (see above).
```
(The parser detects the missing `;` after the declaration and the error handler prints the message.)

### 2. Unmatched brace (`input_error_brace.c`)

**Input:**
```c
int main() {
    int a;
    a = 5;
```
(no closing `}`)

**Output (syntax phase):**
```
Line 5:
There is an opening brace '{' without a matching closing brace '}'.
```

### 3. Unknown symbol (`input_error_unknown.c`)

**Input:**
```c
int main() {
    int a;
    a = 5 @ 3;
}
```

**Output:**
```
Line 3:
Unknown symbol '@'. This character is not part of the supported C subset.

Lexical analysis found errors (see above).
```

---

## How Errors Are Detected and Converted to English

| Where | Detection | Error type (example) | English template (Week 8) |
|-------|-----------|----------------------|----------------------------|
| Lexer | Identifier starts with digit or invalid char | `ERR_INVALID_IDENTIFIER` | "Variable names must start with a letter or underscore..." |
| Lexer | Character not in operator/delimiter set | `ERR_UNKNOWN_SYMBOL` | "Unknown symbol 'X'. This character is not part of the supported C subset." |
| Lexer | Digit followed by letter or '.' | `ERR_INVALID_NUMBER` | "Invalid number format. Use integer literals only." |
| Lexer | Unclosed `"` | `ERR_UNTERMINATED_STRING` | "String literal is not closed. Add a closing double quote." |
| Parser | No `;` after declaration/statement | `ERR_MISSING_SEMICOLON` | "Every statement in C must end with a semicolon. Add ';' at the end of this line." |
| Parser | Extra `}` or missing `}` | `ERR_UNMATCHED_BRACE` | "Closing brace '}' without matching '{'" / "Opening brace '{' without matching '}'." |
| Parser | Mismatched `(` or `)` | `ERR_UNMATCHED_PAREN` / `ERR_MISSING_PAREN` | Messages about matching parentheses. |
| Parser | Wrong token in current context | `ERR_UNEXPECTED_TOKEN` | "Unexpected token 'X' here. Expected: Y." |
| Parser | No expression where required | `ERR_EXPECTED_EXPRESSION` | "Expected an expression here (e.g. number, variable, or arithmetic expression)." |

The **error handler** defines an `ErrorType` enum and a function `getHumanReadableExplanation(ErrorType, ErrorContext)`. The context carries line number, the offending token/symbol, and optionally what was expected. Both lexer and parser call `printError(line, type, context)`, which prints the line number and the explanation, and for missing semicolon adds the extra line: "C requires ';' at the end of every statement."

---

## Token Output Format (Week 6)

Tokens are represented in the form:

- `KEYWORD(int)` `KEYWORD(main)` `IDENTIFIER` `ASSIGN` `NUMBER` `SEMICOLON(;)`
- Delimiters: `DELIMITER(()` `DELIMITER())` `DELIMITER({)` `DELIMITER(})`
- Operators: `OPERATOR(+)` `OPERATOR(-)` etc.

The lexer stores these in `Token` (type, value, line). The same tokens are fed to the parser.

---

## Viva-Oriented Summary

- **Weeks 5–6:** Token types and grammar are defined; lexer does character-by-character scan, token generation, line tracking, and lexical error detection with human-readable messages.
- **Week 7:** Recursive descent parser builds AST (Program, Declaration, Assignment, IfStatement, WhileStatement, Expression); syntax errors (missing `;`, braces, parentheses, unexpected token) are reported.
- **Week 8:** Error handler maps each error code to a fixed English explanation and prints "Line N: ..." with optional hint (e.g. semicolon rule).

All code is modular, commented, and compiles with **g++ -std=c++17** without external parser generators.
