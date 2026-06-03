# Compiler

This is a simple compiler written for an undergraduate course in Program Translation (Compiler Construction).

## Prerequisites

### Linux / macOS
- `g++` with C++11 support
- `make`

### Windows (MinGW / MSYS2)
1. Download and install **MSYS2** from [https://www.msys2.org/](https://www.msys2.org/)
2. Open the MSYS2 terminal and install the required tools:
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc make
   ```
3. The tools will be available at `C:\msys64\ucrt64\bin\` and `C:\msys64\usr\bin\`

---

## Usage

### Step 1 — Build the compiler

**Linux / macOS:**
```bash
make
```

**Windows (PowerShell):**
```powershell
$env:PATH = 'C:\msys64\usr\bin;C:\msys64\ucrt64\bin;' + $env:PATH; make
```
This builds `comp` and `asmb` (or `.exe` equivalents on Windows) in the project root directory.

---

### Step 2 — Create a program file

For example, create `myprogram.txt`:

```
! myprogram.txt !
program
var num
start
  let num = 42 ,
  print num ,
end
```

> **Note:** Comments are surrounded by `!` exclamation marks.

---

### Step 3 — Compile the program into assembly code

**Linux / macOS:**
```bash
comp myprogram.txt
```

**Windows (PowerShell):**
```powershell
$env:PATH = 'C:\msys64\usr\bin;C:\msys64\ucrt64\bin;' + $env:PATH; .\comp.exe myprogram.txt
```

This generates `myprogram.asm` in the same directory as your input file.

> **Note:** On Windows, the `.asm` file may be hidden in VS Code because `*.asm` is listed in `.gitignore`.
> To view it, open File Explorer or run `notepad myprogram.asm` in your terminal.

---

### Step 4 — Run the interpreter on the assembly code

**Linux / macOS:**
```bash
asmb myprogram.asm
```

**Windows (PowerShell):**
```powershell
$env:PATH = 'C:\msys64\usr\bin;C:\msys64\ucrt64\bin;' + $env:PATH; .\asmb.exe myprogram.asm
```

## Sample Programs and Language Features

### Variables

```
program
var num
start
  let num = 42 ,
  print num ,
end
```

Output:

```
42
```


### Loops

```
program
var i
start
  let i = 0 ,
  iter (i < 3)
    start
      print i ,
      let i = (i + 1) ,
    end ,
  ,
end
```

Output:

```
0
1
2
```


### Conditionals

```
program
start
if (10 > 5)
  print 1 ,
,
end
```

Output:

```
1
```

#### Supported Operators

* **>** - Greater than
* **<** - Less than
* **:** - Equals


### Arithmetic and Expressions

```
program
start
  print #(((2 + 2) * 3) / 4) ,
end
```

Output:

```
-3
```

**NOTE:** All operators have standard meaning except **#** means *negation*.


### Input

```
program
start
  var num
  read num ,
  print num ,
end
```

The program would print whatever the user input.


### Comments

```
program
start
  ! This is a comment !
  print 1 ,
end
```

Comments are surrounded in exclamation points `!`.

---

## Additional Example Programs

### `myprogram1.txt` — Loop with Accumulator (Sum 0 to 4)

Demonstrates `iter` loop, multiple variables, and arithmetic accumulation.

```
! myprogram1.txt - Loop and arithmetic example !
program
var i
var total
start
  let i = 0 ,
  let total = 0 ,
  iter (i < 5)
    start
      let total = (total + i) ,
      let i = (i + 1) ,
    end ,
  ,
  print total ,
end
```

Expected output (0+1+2+3+4 = 10):

```
10
```

Generated assembly (`myprogram1.asm`) shows loop labels (`L0`, `L1`), stack operations, and conditional branch instructions (`BRZNEG`, `BRZPOS`).

---

### `myprogram2.txt` — All Three Conditional Operators + Negation

Demonstrates `>`, `<`, and `:` (equals) operators and the `#` (negation) operator.

```
! myprogram2.txt - Conditionals and nested scopes example !
program
start
  if (10 > 5)
    print 1 ,
  ,
  if (3 < 2)
    print 0 ,
  ,
  if (7 : 7)
    print 99 ,
  ,
  print #(((2 + 2) * 3) / 4) ,
end
```

Expected output:

```
1
99
-3
```

> `(3 < 2)` is false so `print 0` is **not** executed. `(7 : 7)` is true (equals). `#(((2+2)*3)/4)` = negation of 3 = `-3`.

---

## Error Detection Examples

The compiler detects two categories of errors:

### 1. Semantic Error — Undeclared Variable (`myerroneousprogram1.txt`)

Using a variable without declaring it with `var` is a **semantic error**.

```
! myerroneousprogram1.txt - Semantic Error: using undeclared variable !
program
start
  let x = 10 ,
  print x ,
end
```

Compiler output:

```
Undeclared variable IdentifierToken(x) on line 4
```

The compiler correctly identifies the variable `x` was never declared and halts with a descriptive error message.

---

### 2. Syntax Error — Missing Comma (`myerroneousprogram2.txt`)

Every statement must end with a `,` comma. Omitting it is a **syntax/parse error**.

```
! myerroneousprogram2.txt - Syntax Error: missing comma at end of statement !
program
var num
start
  let num = 42
  print num ,
end
```

Compiler output:

```
Parser print_error_and_exit: KeywordToken(print) on line 6
```

The parser expected a `,` after `let num = 42` but found `print` instead, so it halts and reports the unexpected token and line number.

---

## Frontend

The frontend of our compiler is composed of two parts:

1. Scanner - Converts a stream of characters into tokens
2. Parser - Converts the tokens into a parse tree

The scanner uses a driver and state transition table.



### State Transition Table

The following table is located at `src/compiler/frontend/scanner/state_transition_table/state_transition_table.cpp`.

The function corresponding to the finite automaton driver is `Scanner::read()` in `src/compiler/frontend/scanner/scanner.cpp`.

To edit import `assets/state-transition-table.csv` into your favorite spreadsheet program.

| 0-9         | !            | + - * / < > = : # | . ( ) , { } ; [ ] | a-z         | A-Z         | EoF          | White Space  |
|-------------|--------------|-------------------|-------------------|-------------|-------------|--------------|--------------|
| 1           | 9            | 10                | 11                | 12          | Error       | EoF          | 0            |
| 3           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 2           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 4           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 5           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 6           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 7           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 8           | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| Error       | Integer      | Integer           | Integer           | Integer     | Integer     | Integer      | Integer      |
| 9           | 0            | 9                 | 9                 | 9           | 9           | 9            | 9            |
| Operator    | Operator     | Operator          | Operator          | Operator    | Operator    | Operator     | Operator     |
| Delimiter   | Delimiter    | Delimiter         | Delimiter         | Delimiter   | Delimiter   | Delimiter    | Delimiter    |
| 13          | Identifier   | Identifier        | Identifier        | 13          | 13          | Identifier   | Identifier   |
| 14          | Identifier   | Identifier        | Identifier        | 14          | 14          | Identifier   | Identifier   |
| 15          | Identifier   | Identifier        | Identifier        | 15          | 15          | Identifier   | Identifier   |
| 16          | Identifier   | Identifier        | Identifier        | 16          | 16          | Identifier   | Identifier   |
| 17          | Identifier   | Identifier        | Identifier        | 17          | 17          | Identifier   | Identifier   |
| 18          | Identifier   | Identifier        | Identifier        | 18          | 18          | Identifier   | Identifier   |
| 19          | Identifier   | Identifier        | Identifier        | 19          | 19          | Identifier   | Identifier   |
| Error       | Identifier   | Identifier        | Identifier        | Error       | Error       | Identifier   | Identifier   |

### BNF

The parser enforces the following grammar rules.

\<S> -> **program** \<vars> \<block>

\<block> -> **start** \<vars> \<stats> **end**

\<vars> -> **var** **Identifier** \<vars> | **empty**

\<expr> -> \<H> **+** \<expr> | \<H> **-** \<expr> | \<H> **/** \<expr> | \<H> **\*** \<expr> | \<H>

\<H> -> **#** \<R> | \<R>

\<R> -> ( \<expr> ) | **Identifier** | **Integer**

\<stats> -> \<stat> \<m_stat>

\<m_stat> -> \<stats> | **empty**

\<stat> -> \<in> **,** | \<out> **,** | \<block> **,** | \<ifstat> **,** | \<loop> **,** | \<assign> **,**

\<in> -> **read** **Identifier**

\<out> -> **print** \<expr>

\<ifstat> -> **if** **(** \<expr> \<O> \<expr> **)** \<stat>

\<loop> -> **iter** **(** \<expr> \<O> \<expr> **)** \<stat>

\<assign> -> **let** **Identifier** **=** \<expr>

\<O> -> **<** | **>** | **:**

## Backend

The backend of our compiler is composed of three parts:

1. Static semantics
2. Code generation
3. and optimization

### Static Semantics

The only static semantics imposed by the compiler are proper use of variables. Before using a variable, you must first declare it using the **var** keyword.

In our language scopes are imposed by blocks denoted by **start** and **end**, conditionals denoted by **if**, and loops denoted by **iter**.

For our compiler, we implement **local scoping** in contrast to global scoping.

### Code Generation
We traverse the decorated parse tree for each node generate corresponding assembly code.

### Optimization
For optimization we remove redundant assembly code statements to read from stack memory when we just wrote to that same location in stack memory.

For example, consider the following program:

```
program
var id1
start
let id1 = 2 ,
print id1 ,
end
```

For which the compiler generates the following assembly code:

```
PUSH
PUSH
LOAD 2
STACKW 1
STACKR 1
STORE T0
WRITE T0
POP
POP
STOP
T0 0
```

The optimization removes the `STACKR 1` statement since it is immediately preceded by `STACKW 1`.
