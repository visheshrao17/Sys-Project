# Sys Project

Sys Project is a simple, interactive C-based console application designed to demonstrate basic system-level operations such as math calculations, basic string manipulations, and simulated memory access.

## Features

An interactive menu drives the application, allowing users to choose from the following 12 operations:

- **Math Operations:**
  1. Add two numbers
  2. Subtract two numbers
  3. Multiply two numbers
  4. Divide two numbers
  5. Modulus (remainder)
  6. Power (base^exponent)
- **String Manipulations:**
  7. String length
  8. Convert string to UPPERCASE
  9. Reverse a string
- **Simulated Memory Operations** *(1024 unit memory array)*:
  10. Memory write (poke)
  11. Memory read (peek)
- **Exit**

## Project Structure

The project has been separated into several `.c` and `.h` files to modularize the functionality:

- `Main.c`: Contains the user interface, menu logic, and input handling.
- `Math.c`: Implements basic arithmetic logic (addition, subtraction, multiplication, etc.).
- `String.c`: Contains routines for manipulating strings (length, uppercase, reverse).
- `Memory.c`: Implements a simulated bounded memory array with `peek` and `poke` operations.
- `Sys.c`: Handles system startup/execution boilerplate.
- `os.h`: The main header file grouping different module declarations together.

## How to Build and Run

### Prerequisites

Ensure you have a C compiler installed, such as `gcc` or `clang` (default on macOS).

### Compilation

You can compile the project using following command:

```bash
gcc *.c -o sys_project_run
```

### Execution

Once compiled, run the executable:

```bash
./sys_project_run
```

Follow the on-screen prompts to input numbers and strings and see the results!
