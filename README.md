# Compiler Project

A compiler implementation with the following phases:

## Project Structure

- **include/**: Header files for each compiler phase
  - `lexer.h`: Lexical analysis
  - `parser.h`: Syntax analysis
  - `tac.h`: Three-Address Code generation
  - `optimizer.h`: Code optimization
  - `codegen.h`: Target code generation

- **src/**: Implementation files
  - `main.cpp`: Main entry point

- **input/**: Test input files
  - `input.txt`: Sample source code

- **output/**: Generated output files
  - `tokens.txt`: Lexical analysis output
  - `tac.txt`: Three-Address Code
  - `optimized.txt`: Optimized TAC
  - `target_code.txt`: Final target code

- **docs/**: Documentation
  - `report.pdf`: Project report

## Compilation Phases

1. **Lexical Analysis (Lexer)**: Converts source code into tokens
2. **Syntax Analysis (Parser)**: Builds Abstract Syntax Tree (AST)
3. **Three-Address Code Generation (TAC)**: Generates intermediate code
4. **Optimization**: Improves code efficiency
5. **Code Generation**: Generates target assembly code

## Building the Project

```bash
g++ -std=c++17 src/*.cpp -o compiler -I include/
./compiler
```

## Usage

Place your source code in `input/input.txt` and run the compiler. Output files will be generated in the `output/` directory.
