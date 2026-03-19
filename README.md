# C++ Modules - 42

*This project has been created as part of the 42 curriculum by tmilin.*


## Description

This repository contains all C++ exercises from the 42 common core curriculum, from **CPP00** to **CPP09**. The goal of these modules is to progressively introduce C++ and Object-Oriented Programming (OOP) to students coming from a C background.

Each module focuses on a specific set of concepts and builds upon the previous ones.

---

## Modules Overview

### CPP00 — Namespaces, Classes, Member Functions, I/O Streams
Introduction to the very basics of C++: namespaces, classes, member functions and attributes, `stdio` streams, initialization lists, `static` and `const` keywords.

### CPP01 — Memory Allocation, Pointers to Members, References, Switch
Heap vs stack allocation with `new` and `delete`, pointers to member functions, references vs pointers, the `switch` statement.

### CPP02 — Ad-hoc Polymorphism, Operator Overloading, Orthodox Canonical Form
The Orthodox Canonical Class Form (default constructor, copy constructor, copy assignment operator, destructor), operator overloading, fixed-point numbers, and more operators.

### CPP03 — Inheritance
Class inheritance, base and derived classes, access specifiers, constructor chaining, the diamond problem.

### CPP04 — Subtype Polymorphism, Abstract Classes, Interfaces
Virtual functions, pure virtual functions, abstract classes, interfaces, deep copy vs shallow copy.

### CPP05 — Repetition and Exceptions
Exception handling with `try`, `catch`, `throw`, custom exception classes, nested classes.

### CPP06 — C++ Casts
The four C++ casts: `static_cast`, `dynamic_cast`, `reinterpret_cast`, `const_cast`, and when to use each.

### CPP07 — Templates
Function templates, class templates, template specialization, generic programming.

### CPP08 — Templated Containers, Iterators, Algorithms
STL containers (`vector`, `list`, `map`, `stack`), iterators, STL algorithms (`std::find`, `std::for_each`, etc.).

### CPP09 — STL
Advanced use of the Standard Template Library: `std::map`, `std::stack`, `std::vector`, parsing, and algorithm design with STL tools.

---

## Instructions

### Compilation

Each exercise contains its own `Makefile`. To compile an exercise, navigate to its directory and run:

```bash
make
```

Standard Makefile targets are available across all modules:

```bash
make        # Compile the exercise
make clean  # Remove object files
make fclean # Remove object files and the binary
make re     # fclean + compile
```

### Running

After compilation, run the resulting binary:

```bash
./program_name [arguments_or_not]
```

Refer to each exercise's subject for the expected arguments and behavior.

### Requirements

- C++ compiler supporting **C++98** and recent versions (`g++` or `clang++`)

---

## Resources

### C++ Reference & Documentation

- [cppreference.com](https://en.cppreference.com/w/) — the most complete C++ reference
- [cplusplus.com](https://cplusplus.com/) — beginner-friendly C++ documentation
- [learncpp.com](https://www.learncpp.com/) — structured tutorials covering all C++ concepts

### OOP & Design

- [OOP concepts explained](https://www.geeksforgeeks.org/object-oriented-programming-in-cpp/) — GeeksForGeeks overview
- [The Rule of Three/Five/Zero](https://en.cppreference.com/w/cpp/language/rule_of_three)

### STL

- [STL containers overview](https://en.cppreference.com/w/cpp/container)
- [STL algorithms overview](https://en.cppreference.com/w/cpp/algorithm)

### Exceptions

- [C++ exception handling](https://en.cppreference.com/w/cpp/language/exceptions)

### Casts

- [C++ type casting](https://cplusplus.com/doc/tutorial/typecasting/)

### AI usage

- **Concept clarification** - understanding OOP concepts such as virtual functions, abstract classes, the Orthodox Canonical Form, and template mechanics.
- **STL guidance** - learning which containers and algorithms are best suited for specific problems in CPP08 and CPP09.