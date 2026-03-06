# 14-Week Compiler Design Project - Quick Checklist

## ✅ WEEKS 1-8: COMPLETED

### Week 6: Lexer
- [x] `lexer.h` & `lexer.cpp`
- [x] Token types and tokenization
- [x] String/number literal handling
- [x] Comment support
- [x] Error detection (unknown symbols, invalid identifiers)

### Week 7: Parser
- [x] `parser.h` & `parser.cpp`
- [x] `ast.h` - AST node structures
- [x] Recursive descent parsing
- [x] Expression parsing with precedence
- [x] Error detection (missing semicolons, unmatched braces)

### Week 8: Error Explanation
- [x] `gcc_runner.py` - GCC integration
- [x] `explain.py` - Rule-based explanations
- [x] `run_compiler_explain.py` - Full integration
- [x] Pattern matching for errors
- [x] JSON lookup table (`data/errors_dataset.json`)

---

## 🔄 WEEK 9: Transformer Model Training

### Deliverables
- [ ] Expanded `data/errors_dataset.json` (200+ examples)
- [ ] `train.py` - Full training pipeline
- [ ] `model_compiler_explain/` - Trained model checkpoint
- [ ] Training metrics (loss, BLEU, ROUGE)

### Tasks
- [ ] Install/verify PyTorch, transformers library
- [ ] Collect 200+ error examples
- [ ] Implement `GCCErrorDataset` class
- [ ] Train T5-small model (5 epochs)
- [ ] Evaluate on test set
- [ ] Save model and tokenizer

### Testing
- [ ] Verify model generates explanations
- [ ] Compare AI vs rule-based explanations
- [ ] Test on new unseen errors

---

## 🔄 WEEK 10: Semantic Analysis & Symbol Table

### Files to Create
- [ ] `symbol_table.h` & `symbol_table.cpp`
- [ ] `semantic_analyzer.h` & `semantic_analyzer.cpp`

### Features
- [ ] Variable declaration tracking
- [ ] Scope management (nested blocks)
- [ ] Type information storage
- [ ] Undeclared variable detection
- [ ] Redeclaration detection
- [ ] Type compatibility checking (assignment)

### Testing
- [ ] Test with valid programs
- [ ] Test with semantic errors
- [ ] Test scope handling (nested blocks)
- [ ] Integration with parser → AST → semantic analyzer

---

## 🔄 WEEK 11: Code Generation (Intermediate Representation)

### Files to Create
- [ ] `ir_instruction.h` - IR instruction structure
- [ ] `codegen.h` & `codegen.cpp` - Code generator

### Features
- [ ] Three-address code (TAC) generation
- [ ] Label generation for control flow
- [ ] Variable allocation
- [ ] Expression compilation
- [ ] If/while statement translation
- [ ] Function call handling

### Output
- [ ] Generate `output.ir` file
- [ ] Human-readable IR format
- [ ] Proper instruction ordering

### Optional: Optimizations
- [ ] Constant folding
- [ ] Dead code elimination
- [ ] Common subexpression elimination

---

## 🔄 WEEK 12: Virtual Machine / Interpreter

### Files to Create
- [ ] `vm.h` & `vm.cpp` - Virtual machine
- [ ] `runtime.h` & `runtime.cpp` - Runtime environment

### Features
- [ ] Stack-based execution model
- [ ] Instruction interpreter
- [ ] Variable storage (activation records)
- [ ] Arithmetic operations
- [ ] Control flow (if/while)
- [ ] I/O operations (printf)
- [ ] Function calls (call stack)

### Testing
- [ ] Simple programs (arithmetic)
- [ ] Control flow programs (if/while)
- [ ] Multiple variables
- [ ] Printf statements
- [ ] Complex expressions

---

## 🔄 WEEK 13: Optimization & Profiling

### Files to Create
- [ ] `optimizer.h` & `optimizer.cpp`
- [ ] `profiler.h` & `profiler.cpp`

### Optimizations
- [ ] Register allocation (simulation)
- [ ] Loop unrolling
- [ ] Strength reduction
- [ ] Inlining (simple cases)
- [ ] Function redundancy elimination

### Performance Analysis
- [ ] Execution time tracking
- [ ] Instruction count profiling
- [ ] Memory usage analysis
- [ ] Comparison: optimized vs non-optimized
- [ ] Benchmark suite

### Deliverable
- [ ] Performance report with metrics
- [ ] Before/after comparisons

---

## 🔄 WEEK 14: Integration, Testing & Final Report

### System Integration
- [ ] Full pipeline: Lexer → Parser → Semantic → CodeGen → VM
- [ ] `compiler.py` - Python wrapper
- [ ] CLI with options (`--explain-errors`, `--optimize`, `--profile`)
- [ ] Error handling at each stage

### Testing
- [ ] Unit tests for each component
- [ ] Integration tests
- [ ] Edge case testing
- [ ] Regression testing
- [ ] Error recovery testing

### Documentation
- [ ] `ARCHITECTURE.md` - System design
- [ ] `USER_MANUAL.md` - Usage guide
- [ ] `ALGORITHMS.md` - Algorithm explanations
- [ ] `API_REFERENCE.md` - Function reference
- [ ] Updated `README.md`

### Test Suite Organization
- [ ] `test_suite/test_lexer.py`
- [ ] `test_suite/test_parser.py`
- [ ] `test_suite/test_semantic.py`
- [ ] `test_suite/test_codegen.py`
- [ ] `test_suite/test_vm.py`
- [ ] `test_suite/test_cases/` - Test C programs

### Demo Programs
- [ ] Simple arithmetic
- [ ] Variables and assignments
- [ ] Control flow (if/while)
- [ ] Complex expressions
- [ ] Error demonstrations

### Final Report
- [ ] Executive summary
- [ ] Architecture overview (diagrams)
- [ ] Implementation details
- [ ] Testing methodology & results
- [ ] Performance analysis
- [ ] Lessons learned
- [ ] Future enhancements
- [ ] Code statistics (lines, complexity)

### Deliverable Format
- [ ] PDF report with all sections
- [ ] Code repository organized
- [ ] All tests passing
- [ ] Demo working smoothly

---

## File Structure (Final)

```
hello/
├── lexer.{h,cpp}
├── parser.{h,cpp}
├── ast.h
├── error_handler.{h,cpp}
├── symbol_table.{h,cpp}           (Week 10)
├── semantic_analyzer.{h,cpp}      (Week 10)
├── codegen.{h,cpp}                (Week 11)
├── ir_instruction.h               (Week 11)
├── vm.{h,cpp}                     (Week 12)
├── runtime.{h,cpp}                (Week 12)
├── optimizer.{h,cpp}              (Week 13)
├── profiler.{h,cpp}               (Week 13)
├── main.cpp
├── build.bat
│
├── gcc_runner.py
├── explain.py
├── run_compiler_explain.py
├── train.py                       (Week 9+)
├── compiler.py                    (Week 14)
│
├── test_suite/                    (Week 14)
│   ├── test_*.py
│   └── test_cases/
├── demo/                          (Week 14)
│   └── *.c
├── docs/                          (Week 14)
│   ├── ARCHITECTURE.md
│   ├── USER_MANUAL.md
│   ├── ALGORITHMS.md
│   └── API_REFERENCE.md
│
├── data/
│   └── errors_dataset.json
├── model_compiler_explain/        (Week 9+)
│
├── 14WEEK_PLAN.md
├── README.md
└── requirements.txt
```

---

## Weekly Time Estimates

| Week | Focus | Estimated Hours | Complexity |
|------|-------|-----------------|-----------|
| 9 | ML Training | 20 | Medium |
| 10 | Semantic Analysis | 18 | Medium-High |
| 11 | Code Generation | 22 | High |
| 12 | Virtual Machine | 20 | High |
| 13 | Optimization | 16 | High |
| 14 | Integration & Docs | 24 | Medium |
| **Total** | **14 Weeks** | **~120 hours** | **Comprehensive** |

---

## Success Metrics

### Functionality ✅
- [x] Lexer: Correctly tokenizes all valid C subset constructs
- [x] Parser: Builds correct AST from tokens
- [ ] Semantic: Detects all semantic errors (Week 10)
- [ ] CodeGen: Generates correct IR (Week 11)
- [ ] VM: Executes programs correctly (Week 12)
- [ ] Optimizer: Produces faster code (Week 13)
- [ ] Integration: Full pipeline works end-to-end (Week 14)

### Quality 🎯
- [x] No compilation errors
- [x] No runtime crashes on valid input
- [ ] >80% test coverage (Week 14)
- [ ] Clear error messages
- [ ] Well-documented code

### Educational 📚
- [x] Clear architecture
- [x] Algorithm explanations
- [x] Code comments
- [ ] Comprehensive final report (Week 14)

---

## Next Immediate Steps (Week 9)

1. ✅ Review all Weeks 1-8 code
2. ✅ Ensure all components compile and run
3. [ ] Expand `errors_dataset.json` (start collecting more examples)
4. [ ] Review `train.py` implementation
5. [ ] Set up PyTorch/transformers environment
6. [ ] Plan Week 10 (semantic analysis)

---

**Project Status:** 
- Weeks 1-8: ✅ Complete
- Weeks 9-14: 🚀 Ready to Begin

**Last Updated:** March 3, 2026
