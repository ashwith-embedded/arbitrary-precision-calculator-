# Arbitrary Precision Calculator

## Description

Arbitrary Precision Calculator is a C project developed to perform arithmetic operations on large numbers that cannot be handled by standard integer data types.

In this project, I used a Doubly Linked List to store numbers digit by digit. I implemented addition, subtraction, multiplication, and division using these linked lists. Dynamic memory allocation is used to create nodes and manage the numbers during calculations.

## Features

- Addition of large numbers.
- Subtraction of large numbers.
- Multiplication of large numbers.
- Division with up to 10 decimal places.
- Supports positive and negative numbers.
- Validates operands and arithmetic operators.
- Handles division-by-zero errors.
- Removes leading zeros from numbers and results.

## Technologies and Concepts Used

- **Language:** C
- **Data Structure:** Doubly Linked List
- **Memory Management:** Dynamic Memory Allocation
- **Build Tool:** Makefile
- **Concepts:** Pointers, Structures, Command-Line Arguments, and File Handling.

## How the Project Works

Each number is stored in a Doubly Linked List, where every node holds a single digit.

For example, the number `12345` is stored as:

```text
NULL <- 1 <-> 2 <-> 3 <-> 4 <-> 5 -> NULL
```

The `next` pointer is used to move towards the next digit, while the `prev` pointer allows access to the previous digit.

This makes it possible to perform arithmetic operations from both directions.


## Compilation

Compile the project using:

```bash
make
```

To remove the generated object files and executable:

```bash
make clean
```

## Execution

Run the program by passing two operands and an operator through command-line arguments.

**Syntax:**

```bash
./program operand1 operator operand2
```

## Sample Execution

**1. Addition**

```bash
./program 123456789123456789 + 987654321987654321
```

Output:
```text
The Result is : 1111111111111111110
```

**2. Subtraction**

```bash
./program 987654321 - 123456789
```

Output:
```text
The Result is : 864197532
```

**3. Multiplication**

```bash
./program 12345 x 6789
```

Output:
```text
The Result is : 83810205
```

**4. Division**

```bash
./program 10 / 3
```

Output:
```text
The Result is : 3.3333333333
```

## What I Learned

While working on this project, I gained practical experience in:

- Creating and manipulating Doubly Linked Lists.
- Using dynamic memory allocation with `malloc()` and `free()`.
- Working with pointers and double pointers.
- Performing arithmetic operations digit by digit.
- Managing memory during linked list operations.
- Organizing a C project into multiple source files.
- Using Makefile to compile and manage the project.
