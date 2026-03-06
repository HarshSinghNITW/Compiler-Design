# Project 71: Compiler Error Explanation Using NLP

**Objective:** Convert compiler error messages (from **GCC**) into clear, human-readable explanations using an **NLP/Transformer** model.

**Compiler concepts:** Compiler diagnostics (GCC), error handling, integration with compiler output.  
**Security relevance:** Clear explanations reduce insecure "quick fixes" that can introduce vulnerabilities.

---

## Expected work

1. **Collect compiler error messages** – Run GCC on C code and capture stderr (diagnostics).
2. **Train NLP/Transformer model** – Fine-tune a model to map GCC error text → human explanation.
3. **Integrate with compiler diagnostics** – One pipeline: compile with GCC → pass errors to model → print explanations.


---

## Setup (Python)

```bash


# Create venv (recommended)
python -m venv venv
# Windows:
venv\Scripts\activate
# Linux/Mac:
# source venv/bin/activate

pip install -r requirements.txt
```

**Requirements:** Python 3.8+, GCC installed and on `PATH`.

---

## 1. Collect GCC errors

GCC is run on a `.c` file; errors are parsed from stderr.

```bash
python gcc_runner.py path/to/file.c
```

This prints raw stderr and the parsed error list. The rest of the pipeline uses this same mechanism inside `run_compiler_explain.py`.

---

## 2. Dataset

- **File:** `data/errors_dataset.json`
- **Format:** List of `{"gcc_error": "...", "human_explanation": "..."}`.
- Used for:
  - **Training** the transformer (T5).
  - **Rule-based fallback** when the trained model is not present (substring match on error message).

You can extend this file with more GCC error messages and explanations to improve both training and fallback.

### Why you sometimes see a “generic” explanation

If the output shows something like:

> `Explanation: The compiler reported: "..." Fix the syntax...`

that means **no dataset rule matched that exact GCC error message**, so the system used a **generic fallback**.

This is normal because GCC can print many different wordings. Also, one mistake (like a missing semicolon) can cause **multiple follow-up errors** (called “cascade errors”).

### How to make dataset explanations appear for your output

1. Run:

```bash
python run_compiler_explain.py your_file.c
```

2. Copy the important part after `error:` from GCC output (example: `stray '@' in program`).
3. Add a new entry into `data/errors_dataset.json`, for example:

```json
{
  "gcc_error": "error: stray '@' in program",
  "human_explanation": "You typed an invalid character '@'. Remove it or replace it with a valid operator (like +, -, *, /)."
}
```

4. Run again. Now the rule-based explainer can match and print your dataset explanation.

---

## 3. Train the model

```bash
python train.py --data data/errors_dataset.json --model t5-small --output model_compiler_explain --epochs 5
```

- **--data** – Path to the JSON dataset.
- **--model** – Base Hugging Face model (`t5-small`, `facebook/bart-base`, etc.).
- **--output** – Directory where the fine-tuned model and tokenizer are saved.
- **--epochs** – How many **training rounds** to run (default 5). You can think of this as: “show the dataset to the model multiple times so it learns better.”

### Important: training is NOT done every time you run a C file

When you run `train.py`, it “teaches” the model using your dataset and then **saves the learned model files** into `model_compiler_explain/`.

After that:

- `run_compiler_explain.py` / `explain.py` will **load the saved model from `model_compiler_explain/`** (if it exists)
- and use it to generate explanations.

It does **not** retrain automatically each time you run on a `.c` file. Training happens only when you explicitly run `python train.py ...`.

---

## 4. Integrate: run GCC and explain errors

```bash
python run_compiler_explain.py path/to/file.c
```

- Runs **GCC** on `file.c` and collects diagnostics.
- For each error line, gets a human-readable explanation via:
  - **Trained model** (if `model_compiler_explain/` exists and `transformers` is available), or
  - **Rule-based** mapping from `data/errors_dataset.json`.

### What about `.cpp` and `.h` files?

- This project is written to run **GCC on C files** (`.c`) by default.
- Header files (`.h`) are explained **when GCC reports errors inside them** (because they were included from your `.c` file).
- If you want to explain **C++** errors for `.cpp`, change the compiler command in `gcc_runner.py` from `gcc` to `g++` and run:

```bash
python run_compiler_explain.py your_file.cpp
```

Example output:

```
--- GCC reported the following. Human-readable explanations:

input.c:2:10:
  GCC: input.c:2:10: error: expected ';' before '}' token
  Explanation: Every statement in C must end with a semicolon. Add ';' at the end of the line before the closing brace.
```

---

## Project layout (NLP part)

| File / folder | Role |
|---------------|------|
| `gcc_runner.py` | Run GCC, capture stderr, parse error lines (file, line, message). |
| `data/errors_dataset.json` | Pairs (GCC error text, human explanation) for training and fallback. |
| `train.py` | Fine-tune T5 (or other seq2seq) on the dataset; saves model to `model_compiler_explain/`. |
| `explain.py` | Load trained model or use rule-based map; `explain(gcc_error_line)` → human text. |
| `run_compiler_explain.py` | **Main entry:** run GCC on a `.c` file, then explain each error with the NLP module. |
| `requirements.txt` | Python deps: torch, transformers, etc. |

---

## Deliverable

**NLP-based compiler error explanation module** that:

1. Uses **GCC** to produce real compiler errors.
2. Uses a **trained transformer** (and rule fallback) to convert those errors into human-readable explanations.
3. Integrates with compiler diagnostics in a single command: `python run_compiler_explain.py <file.c>`.

No custom parser is required; the compiler (GCC) provides the diagnostics.
