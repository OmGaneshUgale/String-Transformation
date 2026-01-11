# String-Transformation
This project implements a "custom parser and translator" for a simplified assembly‑like language which is just above the assembly and below C.   It tokenizes input instructions, validates syntax, manages subroutine and label declarations, and translates them into target assembly code (ARM‑like instructions).
## ✨ Features

- "Lexical Analysis"
  - Detects tokens such as registers ('Xn', 'Wn'), labels, subroutine names, operators ('+', '-', '*', '<-', etc.), and immediate values.
  - Handles edge cases like empty strings, invalid registers, and undeclared labels.

- "Syntax Validation"
  - Ensures proper declaration and usage of subroutines and labels.
  - Reports errors with line numbers and wrong tokens.

- "Translation"
  - Converts validated instructions into target assembly code (e.g., 'MOV', 'ADD', 'SUB', 'CMP', 'RET').
  - Generates structured output with subroutine prologues(work done while entering the function)/epilogues(work done while exiting funciton).

- "Error Handling"  
  - Detects redeclarations, undeclared usage, and invalid instruction formats.
  - Provides clear error messages.

---

## 📂 Project Structure

- "Key Structures"
  - 'S1Data' → Maintains current parsing state.
  - 'Data2' → Tracks subroutines and labels.
  - 'Translate' → Stores translated instructions.
  - 'Tokeep' → Temporary holder for instruction operands.

## 🏞️ Program Flow

+------------------+
|  Input Program   |
+------------------+
         |
         v
+------------------+
|      Lexing      |
|------------------|
| • Tokenizer      |
| • Detects Tokens |
+------------------+
         |
         v
+------------------+
|    Validation    |
|------------------|
| • Checks Syntax  |
| • Manages Scope  |
+------------------+
         |
         v
+------------------+
|   Translation    |
|------------------|
| • Generates Code |
| • Output Instrs  |
+------------------+
---

## 🚀 Getting Started

### Prerequisites
- GCC or Clang (C99 compatible)
- Linux/Unix environment recommended (Windows supported with minor adjustments)

### Compilation
--On shell enter

gcc -o parser main.c

### Usage

Save your program in a text file, e.g. input.txt:

(example input file)

( $addn
( $addn 2
X1 <- #0
X0 <- #10
X3 <- #0
:add CB X0 == X3 :addno
X1 +<- X0
X0 -<- #1
b :add
:addno X0 <- X1
return
)
)

Run the parser:

./parser input.txt

Output will display translated assembly code or error messages.

🛠️ Example Output

_start :
MOV X0, #1
BL _addn
MOV W8, #93
SVC #0
RET

_addn :
STR FP, [SP, #-8]!
STR LR, [SP, #-8]!
MOV FP, SP

...

📖 Documentation
Token Types: Defined in enum WordType

Instruction Types: Defined in enum Instype

Translation Rules: Implemented in translateins()
