# C Programming: Examples and Exercises

A structured collection of C programming examples, exercises, debugging demonstrations, mini projects, and modern C concepts. This repository is designed as a practical companion for students learning C from the fundamentals through professional, multi-file development.

> Work through the folders in numeric order. Each section builds on the concepts introduced in the previous one.

## Why Learn C?

C is the foundation of operating systems, embedded systems, compilers, databases, device drivers, and high-performance applications. Learning C helps you understand:

- How memory is allocated and managed
- How programs interact with files and the operating system
- How to work with pointers and data structures
- How to write efficient, low-level code
- Why undefined behavior and memory errors are dangerous
- How professional C projects are organized and built

## Learning Path

| Section | Topic | What you will learn |
| --- | --- | --- |
| 2 | Introduction to C | Environment setup and a first C program |
| 3 | Basic Output and Program Structure | `main`, `printf`, comments, escape sequences, and program flow |
| 4 | Course Examples and Practice | Additional beginner examples and exercises |
| 5 | Variables and Data Types | Primitive types, constants, operators, and type conversion |
| 6 | Input and Output | User input, formatted output, and strings |
| 7 | Operators and Expressions | Arithmetic, assignment, relational, and logical operations |
| 8 | Decision Making | `if`, `else`, `switch`, and conditional logic |
| 9 | Loops | `while`, `do-while`, and `for` loops |
| 10 | Nested Loops and Patterns | Loop control and pattern-based exercises |
| 11 | Arrays | Array declaration, traversal, searching, and manipulation |
| 12 | Strings | Character arrays, string functions, and string processing |
| 13 | Functions | Function declarations, definitions, parameters, and return values |
| 14 | Pointers | Pointer basics, pointer arithmetic, and memory addresses |
| 15 | File Handling | Text and binary files, reading, writing, and data projects |
| 16 | Structures | User-defined types and structured data |
| 17 | Dynamic Memory | `malloc`, `calloc`, `realloc`, `free`, and memory safety |
| 18 | Multi-file Projects and Builds | Header guards, Make, CMake, and project organization |
| 19 | Debugging and Best Practices | Syntax, runtime, and logical bugs; warnings and clean code |
| 20 | Modern C | C99 and C23 features, portability, attributes, and new keywords |
| 21 | Applied Projects | Contact management and student record systems |
| 22 | Interview and Assessment Practice | Pointer traps, memory behavior, function pointers, and code review |

## Repository Highlights

- Beginner-friendly examples with incremental difficulty
- Clearly separated `Example` and `Exercise` programs
- Buggy and fixed code pairs for debugging practice
- Text and binary file handling examples
- Multi-file projects with Make and CMake support
- C99, C23, and portability demonstrations
- Memory safety and undefined-behavior examples
- Student Record Management and Contact Manager projects

## Getting Started

### Prerequisites

Install one C compiler toolchain:

- GCC
- Clang
- Microsoft Visual C++ Build Tools
- MinGW-w64

You will also benefit from:

- Visual Studio Code
- A terminal or command prompt
- Git

Check whether GCC is available:

```bash
gcc --version
```

### Compile and Run a Program

From the repository root, navigate to a source folder and compile a file.

```bash
cd Section3
gcc firstProgram.c -o firstProgram
./firstProgram
```

On Windows, the executable may be named with an `.exe` extension:

```powershell
cd Section3
gcc firstProgram.c -o firstProgram.exe
.\firstProgram.exe
```

To keep compiler warnings enabled, use:

```bash
gcc -Wall -Wextra -Wpedantic -std=c17 firstProgram.c -o firstProgram
```

## Recommended Practice

For every exercise:

1. Read the example programs in the same section.
2. Attempt the exercise without copying a solution.
3. Compile with warnings enabled.
4. Test normal inputs and edge cases.
5. Use a debugger when the output is unexpected.
6. Refactor the program until it is clear and easy to read.

Useful compiler warnings include:

```text
-Wall       Show common warnings
-Wextra     Show extra warnings
-Wpedantic  Enforce standard C diagnostics
-Werror     Treat warnings as errors
```

Example:

```bash
gcc -Wall -Wextra -Wpedantic -std=c17 program.c -o program
```

## Project Structure

```text
CLanguage/
|-- Section2/
|-- Section3/
|-- ...
|-- Section17/
|-- Section18/
|   |-- Lecture1/
|   |-- Lecture2/
|   |-- Lecture3/
|   |-- Lecture4/
|   |-- Lecture5/
|   `-- Lecture6/
|-- Section19/
|-- Section20/
|-- Section21/
|   |-- Contact_Manger/
|   `-- Student_Record_m/
`-- Section22/
```

Most early sections contain `Example` and `Exercise` source files. Later sections use lecture-based folders and complete application projects.

## Building the Larger Projects

### Make

Some projects include a `Makefile`. From that project directory, run:

```bash
make
```

Run the available tests when provided:

```bash
make test
```

Clean generated files:

```bash
make clean
```

### CMake

For a project containing `CMakeLists.txt`:

```bash
cmake -S . -B build
cmake --build build
```

Run the resulting executable from the appropriate build or project directory.

## Course Projects

### Contact Manager

Located in `Section21/Contact_Manger/`, this project demonstrates a practical contact-management application and file-based data handling.

### Student Record Management System

Located in `Section21/Student_Record_m/`, this multi-file project demonstrates:

- Structures and modular source files
- Header files and prototypes
- Safe input helpers
- Binary file storage
- Search, update, and delete operations
- Make and CMake builds
- Simple scripted tests

See [Student Record Management System](/Section21/Student_Record_m/README.md) for project-specific build instructions.

## Debugging

Debugging is part of professional C development. Sections 19 and 22 include examples involving:

- Array out-of-bounds access
- Uninitialized variables
- Null pointers
- Use-after-free
- Memory leaks
- Signed overflow
- Dangling pointers
- Incorrect pointer use
- Debugger checkpoints

When a program crashes or behaves unexpectedly:

```bash
gcc -g -O0 -Wall -Wextra program.c -o program
```

Then open the executable in GDB, LLDB, or Visual Studio and inspect variables, breakpoints, and call stacks.

## Contributing

Contributions are welcome. Good contributions include:

- A clearer example
- A correctly explained exercise
- A bug fix
- A portable alternative implementation
- A new test case
- Improved documentation

Before submitting a change:

1. Make sure the code compiles.
2. Enable relevant compiler warnings.
3. Avoid committing generated executables or build directories.
4. Keep names and folders consistent with the section.
5. Explain what problem the change solves.

## Learning Checklist

- [ ] Write and run a C program
- [ ] Understand variables and data types
- [ ] Use functions and loops correctly
- [ ] Work with arrays and strings
- [ ] Understand pointers and memory addresses
- [ ] Read and write files
- [ ] Create and use structures
- [ ] Use dynamic memory safely
- [ ] Organize a multi-file project
- [ ] Debug memory and undefined-behavior issues
- [ ] Build a complete C application

## License

No license is currently specified. Consult the repository owner before using this material in a commercial or redistributed product.

---

**Happy coding, and keep building!** Every completed exercise is another step toward becoming a confident C programmer.
