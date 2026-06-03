# 🚀 Custom Compiler Project: Complete User Guide

Welcome to the Complete User Guide for our Custom Compiler Project! This document is written specifically for beginners and covers everything you need to know about the language, how it works, and how to use the compiler effectively. You can use this guide as a presentation for your project.

---

## 🌟 What is this project?

A **compiler** is a special program that translates code written by humans (which is easy for us to read) into low-level instructions that a computer can understand and execute. 

This project is our very own custom-built language and compiler! It consists of two main pieces:

1. **The Compiler (`comp.exe`)**: You write your program in our custom language and save it as a text file (like `hello.txt`). The compiler reads this file and translates it into a lower-level language called **assembly** (saving it as `hello.asm`). It also checks for mistakes, like making sure you declared variables properly.
2. **The Assembler (`asmb.exe`)**: This program acts as the "machine". It reads the translated `hello.asm` file and executes the instructions line-by-line to produce your final output!


---

## 🛠️ Setup & Installation

We have built this compiler to run natively on Windows! Because it was built with C++, you will need to install a tool called **MSYS2** to provide the necessary background files (DLLs) to run the programs.

### 1. Install MSYS2
Download and install **MSYS2** from [https://www.msys2.org/](https://www.msys2.org/).

### 2. Configure Your Terminal
Whenever you want to run the compiler or assembler, open a **PowerShell** terminal, navigate to this project folder, and run this command once to link the necessary background files:
```powershell
$env:PATH = 'C:\msys64\usr\bin;C:\msys64\ucrt64\bin;' + $env:PATH
```

### 3. (Optional) Build from Source
If you are presenting the project and already have `comp.exe` and `asmb.exe` in your folder, you can skip this step! 
If you want to re-compile the source code from scratch, open the MSYS2 terminal (`MSYS2 MSYS` from your start menu), install the required tools with `pacman -S mingw-w64-ucrt-x86_64-gcc make`, and then run `make` in your PowerShell window.

---

## 💻 Writing Your First Program

Let's write a simple program. Create a file called `hello.txt` and add the following:

```text
! My First Program !
program
var num
start
  let num = 42 ,
  print num ,
end
```

### Understanding the Structure
* `! ... !` - **Comments**: Anything surrounded by exclamation marks is a comment and ignored by the compiler.
* `program` - The required starting keyword for every program.
* `var num` - **Variable Declaration**: Every variable must be declared with `var` before the main block.
* `start` / `end` - **Scope Blocks**: These define the start and end of a section of code.
* `let ... = ...` - **Assignment**: Used to assign a value to a variable.
* `,` - **Statement Terminator**: Every statement **must** end with a comma.

---

## ⚙️ Compiling and Running

Once you've written your program, running it is a simple 2-step process.

*(Make sure your terminal is still configured with the `$env:PATH` from the Setup step!)*

### Step 1: Compile the Code
```powershell
.\comp.exe hello.txt
```
This generates a file called `hello.asm` in the same directory. This file contains the lower-level instructions that the machine understands.

### Step 2: Run the Assembly
```powershell
.\asmb.exe hello.asm
```
**Output:**
```
42
```

---

## 📖 Language Reference

Our language is simple but powerful enough to handle logic, arithmetic, and iteration.

### 1. User Input and Output
You can read user input from the console and print results to the screen.

```text
program
var x
start
  read x ,
  print (x + 10) ,
end
```
* `read <var>`: Asks the user to type a number.
* `print <expr>`: Evaluates the expression and prints it.

### 2. Arithmetic & Expressions
You can build mathematical expressions using `+`, `-`, `*`, and `/`.
**Important Note:** To make a number negative, use the `#` (negation) operator!

```text
program
start
  ! Prints the negation of (5 * 2), which is -10 !
  print #(5 * 2) ,
end
```

### 3. Conditionals (If Statements)
You can run code conditionally based on standard comparisons.
* `>` : Greater Than
* `<` : Less Than
* `:` : Equals

```text
program
var score
start
  let score = 100 ,
  if (score > 50)
    print 1 ,
  ,
end
```
*(Notice the trailing comma `,` after the `if` block!)*

### 4. Loops (Iter)
The `iter` keyword is used to create loops that repeat while a condition is true.

```text
program
var count
start
  let count = 0 ,
  iter (count < 3)
    start
      print count ,
      let count = (count + 1) ,
    end ,
  ,
end
```
**Output:**
```
0
1
2
```

---

## 🐛 Troubleshooting & Errors

When building code, you might make a mistake. The compiler is designed to catch two types of errors to help you debug:

### 1. Syntax Errors (Typographical Mistakes)
If you forget a comma or spell a keyword wrong, the **Parser** will catch it.
```text
program
var num
start
  let num = 42
  print num ,
end
```
**Compiler Output:**
`Parser print_error_and_exit: KeywordToken(print) on line 6`
*(It tells you that it unexpectedly encountered `print` because it was expecting a `,` comma after `42`)*.

### 2. Semantic Errors (Logic Mistakes)
If you try to use a variable that you never declared, the **Static Semantics Analyzer** will catch it.
```text
program
start
  let x = 10 ,
  print x ,
end
```
**Compiler Output:**
`Undeclared variable IdentifierToken(x) on line 4`

---

## 🎯 Conclusion

This project successfully demonstrates the end-to-end pipeline of language translation:
1. **Scanning (Lexical Analysis)**: Grouping characters into meaningful tokens.
2. **Parsing**: Organizing tokens into an Abstract Syntax Tree (AST).
3. **Semantics & Code Generation**: Ensuring logic rules and translating the AST into executable Assembly.
4. **Optimization**: Removing redundant assembly instructions.
5. **Execution**: The virtual assembler runs the generated code perfectly on Windows.

Enjoy building and presenting your Custom Compiler! 🚀
