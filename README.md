# MISCS — Mini Instruction Set CPU Simulator

> A lightweight CPU simulator written in C, capable of executing a custom assembly-like instruction set with full register, memory, ALU, and control flow support.

![Language](https://img.shields.io/badge/Language-C-blue)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen)
![License](https://img.shields.io/badge/License-MIT-yellow)

---

## Author

| Field                | Details                                                            |
|----------------------|--------------------------------------------------------------------|
| **Name**             | Karan Joy Kundu                                                    |
| **Roll**             | 2409056                                                            |
| **Batch**            | 2024                                                               |
| **Program**          | B.Sc. in Electrical & Communication Engineering                    |
| **Year / Semester**  | 1st Year, 2nd Semester                                             |
| **Institution**      | Khulna University of Engineering & Technology (KUET), Bangladesh   |
| **Completed**        | March 10, 2026                                                     |
| **Development Time** | ~5 days                                                            |

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Folder Structure](#folder-structure)
- [Instruction Set](#instruction-set)
- [How to Compile and Run](#how-to-compile-and-run)
- [The Path Problem](#the-path-problem)
- [How to Write a Program](#how-to-write-a-program)
- [Sample Programs](#sample-programs)
- [Error Handling](#error-handling)
- [Execution Log](#execution-log)
- [Code Walkthrough](#code-walkthrough)
- [C Functions & Library Calls](#c-functions--library-calls)
- [User-Defined Functions](#user-defined-functions)
- [Known Limitations](#known-limitations)
- [Future Improvements](#future-improvements)

---

## Overview

MISCS is a mini CPU simulator written in C that mimics the core behavior of a real processor. It supports three general-purpose registers, 100 memory slots, an arithmetic logic unit (ALU), a program counter (PC), and a zero flag (ZF) for conditional branching.

Programs are written as plain text files using a simplified instruction set and loaded at runtime. Each executed instruction is logged to a file for inspection and debugging.

**How it works — the fetch-decode-execute cycle:**

Every real CPU in existence runs the same fundamental loop. MISCS implements this loop explicitly:

1. **Fetch** — the program counter (PC) points to the current line. `fetch()` copies that line into a working buffer.
2. **Decode** — `strtok()` splits the raw instruction string into three parts: the opcode (e.g. `ADD`), the first operand (e.g. `A`), and the second operand (e.g. `B` or `5`). This step is called parsing.
3. **Execute** — `execute()` receives the decoded parts and runs the correct operation. Arithmetic goes to the ALU, jumps go to the control unit.

After execute, PC increments by 1 and the cycle repeats — until `HALT` is reached or an error occurs.

---

## Features

- Three general-purpose registers: `A`, `B`, `C`
- 100-slot integer memory array
- Full arithmetic support: `ADD`, `SUB`, `MUL`, `DIV`, `MOD`
- Memory operations: `STORE`, `LOAD`
- Conditional and unconditional jumps: `JMP`, `JZ`
- Comparison with zero flag: `CMP`
- Immediate value support — use numbers directly as operands (e.g. `SUB B 1`)
- Comment support — lines starting with `;` are ignored
- Execution logging to `logs/log.txt`
- Error detection: division by zero, invalid register, out-of-bounds memory, invalid instruction, PC overflow

---

## Folder Structure

```
MISCS/
├── miscs.c              ← Source code
├── miscs.exe            ← Compiled executable
│
├── programs/            ← Program text files
│   ├── add.txt
│   ├── sub.txt
│   ├── mul.txt
│   ├── div.txt
│   ├── mod.txt
│   ├── factorial.txt
│   ├── fibonacci.txt
│   ├── power.txt
│   ├── gcd.txt
│   └── ...
│
└── logs/
    └── log.txt          ← Execution log (auto-generated)
```

---

## Instruction Set

All instructions are written one per line. Line numbers start from **0**.

| Instruction | Syntax         | Description                                          |
|-------------|----------------|------------------------------------------------------|
| `LOAD`      | `LOAD A 10`    | Load the value 10 into register A                    |
| `ADD`       | `ADD A B`      | A = A + B                                            |
| `ADD`       | `ADD A 5`      | A = A + 5 (immediate value)                          |
| `SUB`       | `SUB A B`      | A = A - B                                            |
| `SUB`       | `SUB A 1`      | A = A - 1 (immediate value)                          |
| `MUL`       | `MUL A B`      | A = A × B                                            |
| `DIV`       | `DIV A B`      | A = A ÷ B (stops if B = 0)                           |
| `MOD`       | `MOD A B`      | A = A mod B — remainder of division (stops if B = 0) |
| `STORE`     | `STORE A 5`    | Store value of A into memory[5]                      |
| `PRINT`     | `PRINT A`      | Print the value of register A to console             |
| `CMP`       | `CMP A B`      | Set zero flag (ZF=1) if A == B                       |
| `CMP`       | `CMP A 0`      | Set zero flag (ZF=1) if A == 0                       |
| `JMP`       | `JMP 3`        | Unconditionally jump to line 3                       |
| `JZ`        | `JZ 7`         | Jump to line 7 only if zero flag (ZF) is set         |
| `HALT`      | `HALT`         | Stop the simulator                                   |
| `;`         | `; your note`  | Comment line — ignored by the simulator              |

**Registers:** `A`, `B`, `C` — all store integer values, initialized to 0.

**Immediate values:** `ADD`, `SUB`, `MUL`, `DIV`, `MOD`, and `CMP` all accept either a register or a plain number as the second operand. This is handled internally by `getValue()` — a helper function that checks whether arg2 is a register name and returns its current value, or treats it as a number and converts it with `atoi()`. This means `ADD A B` and `ADD A 5` both work through the same code path.

---

## How to Compile and Run

**Compile:**
```bash
gcc miscs.c -o miscs
```

**Run:**
```bash
./miscs
```

Output prints to the console. Execution log is saved to `logs/log.txt`.

---

## The Path Problem

When you open `miscs.c` you will see this line inside `loadProgram()`:

```c
FILE *fp = fopen("programs/factorial.txt", "r");
```

This is a **relative path** — it looks for the `programs/` folder relative to wherever you run the executable from. For this to work, you must run `miscs.exe` from inside the `MISCS/` folder, not from somewhere else on your computer.

**To run a different program**, change the filename:
```c
FILE *fp = fopen("programs/fibonacci.txt", "r");  // ← change this
```

Then recompile:
```bash
gcc miscs.c -o miscs
./miscs
```

**Why not hardcode the full path?**

A hardcoded absolute path like `C:\Users\pc\Desktop\MISCS\programs\factorial.txt` only works on one specific machine. If anyone clones this repo and tries to run it, it will instantly fail because their path is different. Relative paths work on any machine as long as the folder structure is kept intact.

---

## How to Write a Program

1. Create a new `.txt` file inside the `programs/` folder (e.g. `myprogram.txt`)
2. Write one instruction per line using the supported instruction set
3. Always end the file with `HALT`
4. Update the filename in `loadProgram()` inside `miscs.c` — change `"programs/factorial.txt"` to `"programs/yourfile.txt"`
5. Recompile and run

**Example — add two numbers:**
```
; add.txt — adds 10 and 5, prints result
; expected output: 15
LOAD A 10
LOAD B 5
ADD A B
PRINT A
HALT
```

**Important notes:**
- Line numbers start from **0** — used for `JMP` and `JZ` targets
- No labels or blank lines — the simulator reads every line as an instruction
- Lines starting with `;` are treated as comments and skipped
- Memory indices must be between **0 and 99**

---

## Screenshots

**Terminal Output** — factorial of 5 = 120
![Terminal Output](screenshots/terminal_output.png)

**Execution Log** — step by step instruction log
![Execution Log](screenshots/log_output.png)

**Folder Structure** — project organization
![Folder Structure](screenshots/folder_structure.png)

---

## Sample Programs

| File                     | Description                                               | Output      |
|--------------------------|-----------------------------------------------------------|-------------|
| `add.txt`                | Addition: 10 + 5                                          | 15          |
| `average.txt`            | Average of three numbers: (10+20+30) / 3                  | 20          |
| `countdown.txt`          | Count down from 5 to 0                                    | 5 4 3 2 1 0 |
| `div.txt`                | Division: 20 / 4                                          | 5           |
| `even_odd.txt`           | Even/odd check -- 0 = even, 1 = odd                       | 0 or 1      |
| `factorial.txt`          | Factorial: 5! = 120                                       | 120         |
| `fibonacci.txt`          | Fibonacci sequence — change C to control depth            | varies      |
| `gcd.txt`                | Greatest common divisor of two numbers                    | varies      |
| `max.txt`                | Find the maximum of two numbers                           | varies      |
| `min.txt`                | Find the minimum of two numbers                           | varies      |
| `mod.txt`                | Remainder: 17 mod 5                                       | 2           |
| `mul.txt`                | Multiplication: 6 x 7                                     | 42          |
| `mul_using_add.txt`      | Multiplication via repeated addition -- no MUL instruction| varies      |
| `percentage.txt`         | Percentage: 30% of 200                                    | 60          |
| `power.txt`              | Power: 2^8 = 256                                          | 256         |
| `program.txt`            | General-purpose test program                              | varies      |
| `quotient_remainder.txt` | Quotient and remainder of integer division                | varies      |
| `square.txt`             | Square of a number: 9^2 = 81                              | 81          |
| `sub.txt`                | Subtraction: 20 - 8                                       | 12          |
| `sum_of_n_numbers.txt`   | Sum of integers 1 to N                                    | varies      |
| `triangle_area.txt`      | Area of a triangle: (base x height) / 2                   | varies      |

---

## Error Handling

The simulator detects and reports the following errors, then stops execution:

| Error                        | Message                                              |
|------------------------------|------------------------------------------------------|
| Invalid register name        | `Error: Invalid register 'X' at line N`              |
| Invalid instruction          | `Error: Invalid instruction at line N -> INSTR`      |
| Division by zero             | `Error: Division by zero at line N`                  |
| Modulo by zero               | `Error: Modulo by zero at line N`                    |
| Memory index out of range    | `Error: Invalid memory index N at line N`            |
| Program counter out of bounds| `Program counter out of bounds`                      |

---

## Execution Log

Every instruction executed is logged to `logs/log.txt` in the format:

```
Executed LOAD A 5 -> A=5
Executed LOAD B 1 -> B=1
Executed LOAD C 1 -> C=1
Executed CMP B A -> ZF=0, no jump
Executed JZ 8 -> ZF=0, no jump
Executed ADD B 1 -> A=5, B=2, C=1
Executed MUL C B -> A=5, B=2, C=2
Executed JMP 3 -> jumped to line 3
Executed PRINT C -> printed C
Executed HALT -> CPU halted
```

Jump instructions (`JMP`, `JZ`) are now fully logged — showing whether a jump fired and which line it went to. The log is written in real time using `fflush()` after every instruction, so it is preserved even if the program terminates unexpectedly.

---

## Code Walkthrough

A section-by-section explanation of how `miscs.c` works for anyone reading the source code.

**Global Variables**

The CPU's internal state lives as global variables so every function can access them without passing them around. `A`, `B`, `C` are the three registers. `PC` tracks which line runs next. `running` is the loop switch — set to 0 by `HALT` or any error. `ZF` is the zero flag set by `CMP` and read by `JZ`. `logFile` is the file pointer for `log.txt`.

**`loadProgram()`**

Opens the `.txt` program file and reads every line into `program[][]` — a 2D array of 50 lines each up to 100 characters. `fgets()` reads one line at a time. `strcspn()` removes the `\n` that `fgets` leaves at the end of every line by finding its position and replacing it with `\0`, which terminates the string there. Lines starting with `;` are skipped — these are comments.

**`fetch()`**

Checks that PC is within valid range, then copies `program[PC]` into the instruction buffer using `strcpy()`. A copy is made — not a direct reference — because `strtok()` in the next step will destroy the string by replacing spaces with `\0`. The copy is sacrificial; `program[][]` stays intact.

**Parsing in `main()`**

After `fetch()`, the raw instruction string (e.g. `"ADD A B"`) is split into three tokens using `strtok()`. The delimiter `" "` means split on spaces. The first call passes the string and returns `"ADD"`. Subsequent calls pass `NULL` — meaning continue from where you left off — and return `"A"` then `"B"`. This process of breaking a raw string into meaningful pieces is called **parsing**. The three results are `op` (opcode), `arg1` (first operand), `arg2` (second operand).

**`getValue()`**

A helper that resolves arg2 to an integer. If arg2 is `"A"`, `"B"`, or `"C"` it returns the current value of that register. Otherwise it calls `atoi()` to convert the number string. This is what allows both `ADD A B` and `ADD A 5` to work through the same code path — `getValue()` unifies both cases transparently.

**`execute()`**

A large if-else chain — each branch handles one instruction. `LOAD` uses `atoi()` directly since arg2 is always a number. Arithmetic instructions (`ADD`, `SUB`, `MUL`, `DIV`, `MOD`) use `getValue()` so arg2 can be either a register or number. `DIV` and `MOD` include division-by-zero checks. `STORE` validates the memory index is within 0–99. `JMP` sets PC directly. `CMP` uses the ternary operator `? 1 : 0` to set ZF. `JZ` only sets PC if ZF is already 1. `HALT` sets `running = 0`.

**`incrementPC()` — Call by Reference**

```c
void incrementPC(int *pc) { (*pc)++; }
```

Called as `incrementPC(&PC)` — the `&` passes the address of PC, not its value. Inside the function, `*pc` dereferences the pointer to reach the real PC and increments it. Without the `*`, only a local copy would change and the real PC would stay the same. This demonstrates call by reference explicitly using the `&` and `*` operators.

**`logInstruction()`**

Writes what just happened to `log.txt`. Uses `pcBeforeExec` — the PC value saved before `fetch()` ran — because by the time logging happens, PC has already been incremented. Without `pcBeforeExec`, the wrong instruction line would be logged. `fflush()` is called after every write to force the data to disk immediately rather than holding it in a buffer.

**Main loop**

```
save pcBeforeExec → fetch → parse → validate → incrementPC → execute → log
```

PC is incremented before `execute()` runs. This means jump instructions like `JMP 3` set PC to 3 inside `execute()`, and that value is not overwritten — the next `fetch()` correctly reads line 3.

---

## C Functions & Library Calls

Key standard library functions used in the source code and what they do:

| Function              | Header       | Description                                                                 |
|-----------------------|--------------|-----------------------------------------------------------------------------|
| `fopen(path, mode)`   | `<stdio.h>`  | Opens the program file (`"r"`) and log file (`"w"`)                         |
| `fclose(fp)`          | `<stdio.h>`  | Closes a file after reading or writing                                      |
| `fgets(buf, n, fp)`   | `<stdio.h>`  | Reads one line at a time from the program file into `program[][]`           |
| `fprintf(fp, ...)`    | `<stdio.h>`  | Writes formatted execution data to the log file                             |
| `fflush(fp)`          | `<stdio.h>`  | Forces buffered log data to disk immediately — prevents data loss on crash  |
| `printf(...)`         | `<stdio.h>`  | Prints register values, errors, and the startup banner to console           |
| `strtok(str, delim)`  | `<string.h>` | Splits each instruction line by spaces into `op`, `arg1`, `arg2`           |
| `strcpy(dst, src)`    | `<string.h>` | Copies the current instruction from `program[][]` into a buffer in `fetch()`|
| `strcmp(s1, s2)`      | `<string.h>` | Compares instruction and register names — returns 0 if equal                |
| `strcspn(str, chars)` | `<string.h>` | Finds the newline character so it can be stripped from each loaded line     |
| `atoi(str)`           | `<stdlib.h>` | Converts `arg2` string (e.g. `"10"`) into an integer for LOAD, JMP, STORE  |

---

## User-Defined Functions

Functions written from scratch in `miscs.c` that form the core of the simulator:

| Function          | Signature                                                                 | Description                                                                 |
|-------------------|---------------------------------------------------------------------------|-----------------------------------------------------------------------------|
| `loadProgram()`   | `int loadProgram(char program[50][100])`                                  | Opens the `.txt` file, reads every instruction line into `program[][]`, strips newlines, skips comments. Returns line count or -1 on failure. |
| `fetch()`         | `void fetch(char *instruction, char program[50][100])`                    | Copies `program[PC]` into the instruction buffer using a pointer — so the result writes directly back to the caller's variable. |
| `getValue()`      | `int getValue(char *arg)`                                                 | Resolves arg2 to an integer — returns the register's current value if arg is `"A"`, `"B"`, or `"C"`, otherwise converts with `atoi()`. |
| `execute()`       | `void execute(char *op, char *arg1, char *arg2, char program[50][100])`   | The brain of the simulator — dispatches each opcode to the correct operation. Handles all 12 instructions with full error checking. |
| `logInstruction()`| `void logInstruction(FILE *logFile, char *op, char *arg1, char *arg2, char program[50][100], int pcBeforeExec)` | Writes what each instruction did to `log.txt`. Uses `pcBeforeExec` since PC has already moved by the time this runs. |
| `incrementPC()`   | `void incrementPC(int *pc)`                                               | Increments PC using call by reference — `&PC` passes the address, `(*pc)++` modifies the real value. Demonstrates explicit pointer usage. |

- No floating point support — all values are integers
- No string operations
- Only three registers — complex algorithms may require creative use of memory slots
- No stack — `CALL` and `RET` (function calls) are not supported
- File path for input program is hardcoded in `loadProgram()`
- Maximum 50 instructions per program

---

## Future Improvements

- Dynamic menu to select which program to run at startup
- Read program file path from user input instead of hardcoding
- `LOADM` instruction — load a value from memory into a register
- Additional flags: negative flag (NF), overflow flag (OF)
- `CALL` and `RET` instructions with stack support
- Bitwise operations: `AND`, `OR`, `XOR`, `NOT`
- Support for programs longer than 50 lines

---

*MISCS — Developed by Karan Joy Kundu, ECE 1st Year 2nd Semester, KUET Bangladesh (Roll: 2409056, Batch 2024). Completed March 10, 2026 over approximately 5 days of development.*
