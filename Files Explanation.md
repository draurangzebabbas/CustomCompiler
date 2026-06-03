# Files Explanation: A Beginner's Guide to the Compiler Project

Welcome! This document explains the structure of this compiler project in a simple, easy-to-understand way. Think of a compiler as a translator that takes code written by a human and turns it into instructions that a computer can understand. 

Here is the breakdown of all the folders and files in this project:

## The Root Folder
This is the main folder that holds everything together.

* **`comp.exe` and `asmb.exe`**
  * **What is it?** These are the final, ready-to-use programs. `comp.exe` is the compiler itself, and `asmb.exe` is the interpreter that runs the compiled code.
  * **Why is it here?** To provide you with the tools you actually run to compile and execute your custom programs.
  * **What does it do?** `comp.exe` translates your text files into assembly code. `asmb.exe` runs that assembly code.
  * **What happens if it's missing?** You won't be able to run or compile any code until you rebuild the project.
  * **Importance:** Very high. They are the end-products of this whole project!

* **`LICENSE`**
  * **What is it?** A legal document.
  * **Why is it here?** To tell others what they are legally allowed to do with this code (like sharing or modifying it).
  * **What does it do?** Protects the creator's rights while giving permissions to users.
  * **What happens if it's missing?** The legal status of the project becomes unclear, though the code will still work perfectly fine.
  * **Importance:** Low for running the program, high for sharing it publicly.

* **`Makefile`**
  * **What is it?** A recipe book for the computer.
  * **Why is it here?** To automate the complex process of turning raw source code into the final `.exe` programs.
  * **What does it do?** When you type `make` in the terminal, it reads this file to know exactly which files to compile and in what order.
  * **What happens if it's missing?** You would have to manually type long, complicated commands to build the `.exe` files every time you change the code.
  * **Importance:** High for developers.

* **`README.md` and `userguide.md`**
  * **What is it?** The instruction manuals.
  * **Why is it here?** To explain what the project is and how to use it.
  * **What does it do?** Provides step-by-step guides, examples, and rules of the custom programming language.
  * **What happens if it's missing?** New users would be completely lost on how to write code for this compiler or how to run it.
  * **Importance:** High for users.

* **Text files (`myprogram.txt`, `myerroneousprogram1.txt`, etc.)**
  * **What is it?** Example code files written in the custom programming language.
  * **Why is it here?** To test if the compiler is working correctly.
  * **What does it do?** Some contain valid code to see if the compiler generates the right output, while others intentionally contain errors to ensure the compiler catches mistakes.
  * **What happens if it's missing?** You just won't have the built-in examples to play with, but the compiler itself will still function.
  * **Importance:** Medium (great for testing and learning).

---

## The `assets/` Folder
Think of this as the storage closet for data the compiler needs to reference.

* **`state-transition-table.csv`**
  * **What is it?** A spreadsheet that acts like a massive map.
  * **Why is it here?** The compiler needs to read your code character by character and group them into words. This map tells it how to do that.
  * **What does it do?** It tells the "Scanner" (part of the compiler) things like: "If you just read a letter, and the next character is also a letter, keep grouping them together into a word."
  * **What happens if it's missing?** The compiler will have no idea how to read your code and will crash.
  * **Importance:** Critical.

---

## The `build/` Folder
This is the construction zone. 

* **`.o` and `.d` files inside subfolders**
  * **What is it?** Intermediate files created during the building process.
  * **Why is it here?** When building a large project, compiling everything from scratch takes time. These files save the progress of parts that are already done.
  * **What does it do?** Speeds up the building process when you make changes to the source code.
  * **What happens if it's missing?** The computer will just recreate them the next time you build the project.
  * **Importance:** Low (they are automatically generated and can be deleted safely).

---

## The `src/` Folder
This is the heart of the project. It contains the raw "Source Code" written by the programmer.

### Root `src/` Files
* **`main.cpp`**
  * **What is it?** The main control room for the compiler.
  * **Why is it here?** Every C++ program needs a starting point.
  * **What does it do?** It starts the compilation process, calling the other parts of the system in the right order.
  * **Importance:** Critical.
* **`timer.h`**
  * **What is it?** A stopwatch tool.
  * **What does it do?** Measures how fast the compiler finishes its job.

### The `src/asmb/` Folder
* **`main.cpp`**
  * **What is it?** The starting point for the `asmb.exe` program (the interpreter).
  * **What does it do?** It takes the assembly code generated by the compiler and runs it so you can see the final output.

### The `src/compiler/` Folder
This contains the brains of the actual translation process.

* **`compiler.cpp` & `compiler.h`**
  * **What is it?** The manager of the compilation process.
  * **What does it do?** It acts as a bridge between the "frontend" (reading the code) and the "backend" (generating the final instructions).

#### 1. `frontend/`
This section is responsible for reading your text file and understanding what you wrote.
* **`scanner/`**: This acts like the compiler's "eyes". It reads your code letter by letter and groups them into basic words or symbols (called "Tokens"). It uses the `state_transition_table` to figure this out.
* **`parser/`**: This acts like a "grammar checker". It takes the words identified by the scanner and checks if they form valid sentences based on the rules of the language.

#### 2. `token/`
* **What is it?** Definitions of the different "types of words" the scanner can find.
* **Examples**: It contains folders like `identifier` (for variable names), `keyword` (for built-in words like `if` or `print`), and `operator` (for math symbols like `+` or `-`).

#### 3. `node/`
* **What is it?** The building blocks for the "Parse Tree".
* **What does it do?** Once the parser checks your grammar, it builds a tree-like structure in the computer's memory that represents your whole program. These files define what the branches and leaves of that tree look like.

#### 4. `backend/`
Once the frontend has understood your code and built the tree, the backend takes over to do the actual translation.
* **`code_generator/`**: This reads the tree structure and spits out the actual assembly instructions.
* **`optimizer/`**: This looks at the generated assembly instructions and tries to find shortcuts to make the final program run faster or use less memory.
* **`var_stack/`**: This handles memory management, figuring out where your variables (like `let x = 5`) should be stored while the program is running.

---
### Summary: What happens if files in `src/` are missing?
If *any* of the files in the `src/` folder are missing, the compiler will be broken, and the `Makefile` will fail to build the `.exe` programs. Every file here is a crucial puzzle piece needed to translate code successfully!

---

## The Journey of Your Code: From 0 to 100%

To truly understand how all these files work together, let's look at the exact step-by-step journey your code takes when you compile and run it.

### Step 1: You Write the Code (0%)
You create a text file like `myprogram.txt` and write your program. At this point, the computer has no idea what your text means. It's just a sequence of characters on your hard drive.

### Step 2: The Compiler Wakes Up (10%)
You open your terminal and type `comp myprogram.txt`. 
1. The computer launches `comp.exe` (built from `src/main.cpp`).
2. `src/main.cpp` immediately calls the **Compiler Manager** (`src/compiler/compiler.cpp`), telling it to start processing your file.

### Step 3: The Scanner Reads the Characters (30%)
The Manager hands your text over to the **Frontend**—specifically the **Scanner** (`src/compiler/frontend/scanner/scanner.cpp`).
1. The Scanner reads your file letter by letter.
2. It looks at the `state-transition-table.csv` to know how to group the letters. For example, if it reads `l`, `e`, `t`, and then a space, it checks the map and realizes "Aha! This is a Keyword!"
3. The Scanner wraps these grouped letters into neat little packages called **Tokens** (using the files in `src/compiler/token/`). Now, instead of raw text, your program is a list of meaningful Tokens.

### Step 4: The Parser Checks the Grammar (50%)
The Manager then takes this list of Tokens and hands it to the **Parser** (`src/compiler/frontend/parser/parser.cpp`).
1. The Parser looks at the sequence of Tokens and checks if they follow the rules (BNF grammar). For instance, it knows that a `var` Token must be followed by an `identifier` Token (a variable name).
2. If you missed a comma, the Parser will notice that the rules were broken, yell at you with an error message, and stop the process.
3. If everything is correct, the Parser connects all these Tokens into a large, invisible tree structure in the computer's memory called a **Parse Tree** (using the files in `src/compiler/node/`). The tree shows exactly how different parts of your code relate to each other.

### Step 5: The Code Generator Writes Assembly (80%)
Now, the Manager hands the completed Parse Tree over to the **Backend**—specifically the **Code Generator** (`src/compiler/backend/code_generator/code_generator.cpp`).
1. The Code Generator travels along the branches of the Parse Tree.
2. For every instruction it finds (like an addition or a `print` statement), it generates the equivalent, low-level **Assembly Code** instructions that the computer's hardware can actually execute (like `PUSH`, `LOAD`, `STORE`).
3. It also uses the **Var Stack** (`src/compiler/backend/var_stack/var_stack.cpp`) to keep track of where in memory your variables should be kept.

### Step 6: The Optimizer Makes it Faster (90%)
Before saving the final result, the Manager gives the Assembly Code to the **Optimizer** (`src/compiler/backend/optimizer/optimizer.cpp`).
1. The Optimizer looks for silly, redundant instructions that the Code Generator might have accidentally created.
2. For example, if the code says "Save X to memory" and the very next line says "Read X from memory", the Optimizer will delete the "Read" instruction because X is already right there! This makes the final program run faster.

### Step 7: Saving the Assembly File (95%)
The Manager takes the final, optimized Assembly Code and saves it as a new file, `myprogram.asm`. The compiler (`comp.exe`) is now completely done and goes to sleep.

### Step 8: The Interpreter Runs the Code (100%)
The computer still can't run `.asm` files directly. So, you open the terminal again and type `asmb myprogram.asm`.
1. The computer launches `asmb.exe` (built from `src/asmb/main.cpp`).
2. The Interpreter reads the `myprogram.asm` file line by line.
3. It acts like a virtual computer processor, executing the low-level instructions (like doing the math, storing variables in memory, and printing text to your screen).
4. You see your output! The journey is complete!
