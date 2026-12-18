# Baruch C++ Certificate for Financial Engineering

My homework for the QuantNet / Baruch C++ Programming for Financial Engineering course, Levels 1 to 9.

## Environment

| Tool | Version / notes |
|---|---|
| OS | Windows |
| Editor | VS Code + C/C++ extension (`ms-vscode.cpptools`) |
| Compiler | GCC 16.2 (MinGW-w64 UCRT64 via MSYS2), `C:\Users\2115h\Desktop\M2SYS\ucrt64\bin` on `PATH` |
| Boost | 1.92, installed through MSYS2 (used from Level 8) |
| Language | C17 for Levels 1 and 2, C++17 from Level 3 on |

## Layout

Each exercise is its own program with its own `main()`, so each one has its own folder:

```
LevelN/<section>/Ex<k>/
```

A folder holds every source file that exercise needs. When an exercise builds on the one before it, its classes are copied forward and changed there, so every folder builds on its own.

Level 9 is organized differently because its homework is split into groups instead of numbered exercises (see below).

| Level | Section | Topic | Exercises |
|---|---|---|---|
| 1 | `1.3` | Variables, operators and expressions | Ex1-Ex9 |
| | `1.4` | Flow control | Ex1-Ex7 |
| | `1.5` | Functions and scope of variables | Ex1-Ex4 |
| 2 | `1.6` | The preprocessor | Ex1-Ex2 |
| | `1.7` | Pointers and arrays | Ex1-Ex4 |
| | `1.8` | Structures | Ex1 |
| | `1.9` | Input and output | Ex1-Ex2 |
| 3 | `2.2` | The class concept (`Point`) | Ex1-Ex2 |
| | `2.3` | Improving your classes (`Line`, `Circle`, const, inline) | Ex1-Ex7 |
| 4 | `2.4` | Basic operator overloading | Ex1-Ex4 |
| | `2.5` | The free store (`Array` class) | Ex1-Ex3 |
| | `2.6` | Namespaces | Ex1 |
| 5 | `3.4` | Simple inheritance (`Shape` base class) | Ex1-Ex2 |
| | `3.5` | Polymorphism | Ex1-Ex5 |
| | `3.6` | Exception handling | Ex1-Ex2 |
| 6 | `4.2a` | Templates (`Array<T>`) | Ex1 |
| | `4.2b` | Advanced templates (`NumericArray`, `PointArray`, `Stack`) | Ex1-Ex6 |
| 7 | `4.3` | STL containers, iterators and algorithms | Ex1-Ex3 |
| 8 | `5.1` | Boost: smart pointers, tuple, variant, random, statistics | Ex1-Ex5 |
| 9 | `A_B` | Exact option pricing (Groups A and B) | one project |
| | `Level9Code` | Course code for Monte Carlo, Excel and FDM (Groups C to F) | |

Levels 1 and 2 are plain C (no `<iostream>`, no classes), as the course requires. From Level 4 on, the classes live in namespaces: `Dave::CAD` for the shapes, `Dave::Containers` for `Array` and `Stack`, and `Dave::Options` for the Level 9 option classes.

## Build and run

Compile every source file in the exercise folder together. Levels 1 and 2:

```powershell
cd Level1\1.3\Ex1
gcc -Wall -Wextra -std=c17 *.c -o main.exe
.\main.exe
```

Level 3 onward:

```powershell
cd Level5\3.5\Ex4
g++ -Wall -Wextra -std=c++17 *.cpp -o main.exe
.\main.exe
```

VS Code's default "build active file" task compiles only the file that is open, which ends in `undefined reference` linker errors for any exercise with more than one source file. Use the commands above instead.

The template classes from Level 6 on (`Array`, `NumericArray`, `Stack`) include their own `.cpp` at the end of the `.hpp`, behind an `#ifndef ARRAY_CPP`-style guard (the tip from the Level 6 homework). A test program can include the header as usual, and `*.cpp` still builds without duplicate definitions.

To end keyboard input in the `getchar`/`EOF` exercises, press Ctrl+Z and then Enter. Level 2 1.9 stops on Ctrl+A instead, as the assignment asks.

## Comments

Every source file starts with a header block:

```c
/*
 * Objective: What this file is for.
 * Changes:   What changed since the previous exercise (only when something did).
 */
```

Inside the code, there is a comment above each block and at the end of important lines. Where an exercise asks a question ("Are they the same?", "What happens?"), the answer is a comment next to the code that shows it.

## Level 9

`A_B/` is my own project for Groups A and B. The homework asks for one design with a single `main()` covering both groups:

| File | Contents |
|---|---|
| `OptionParams.hpp` | The parameters S, K, T, r, sig and b |
| `OptionException.hpp` | `OptionException` and `InvalidParameterException` |
| `Option.hpp/.cpp` | Abstract base class, with divided-difference greeks |
| `EuropeanOption.hpp/.cpp` | Black-Scholes prices, exact greeks, put-call parity (Group A) |
| `PerpetualAmericanOption.hpp/.cpp` | Perpetual American prices (Group B) |
| `Mesh.hpp/.cpp` | Global function for a range of values with step h |
| `MatrixPricer.hpp` | Templates that price a matrix of parameters, with functors for price, delta and gamma |
| `TestAB.cpp` | The single test program |

`Level9Code/` is an unchanged copy of the course code. The homework says to keep its folder layout, because the course's Visual Studio projects in `Level9Code/Projects` use relative paths into it.

- Group C (Monte Carlo 101) is a written analysis only. With g++, `VI.4/TestMC.cpp` needs `typename` added before `std::vector<T>::const_iterator` on line 24 to compile.
- Group D extends `VI.4/TestMC.cpp` with standard deviation and standard error.
- Groups E (Excel) and F (FDM) use the course's Excel driver, which relies on `#import` of the Office type libraries. They need Visual Studio and Excel; g++ can't build them.
- The course's Visual Studio projects look for Boost at `C:\boost_1_61_0`, so that path has to be changed to the local Boost install.

The answers and batch outputs for Level 9 go in a separate document, as the homework asks.

## Progress

- [x] Level 1: C basics
- [x] Level 2: C preprocessor, pointers, structures, I/O
- [x] Level 3: Classes
- [x] Level 4: Operators, free store, namespaces
- [x] Level 5: Inheritance, polymorphism, exceptions
- [x] Level 6: Templates
- [x] Level 7: STL
- [x] Level 8: Boost
- [ ] Level 9
  - [x] Group A: exact European prices, parity, mesh and matrix pricing, greeks, divided differences
  - [ ] Group B: perpetual American options
  - [ ] Group C: Monte Carlo 101 (written analysis)
  - [ ] Group D: Monte Carlo standard deviation and standard error
  - [ ] Group E: Excel visualization
  - [ ] Group F: finite difference method
