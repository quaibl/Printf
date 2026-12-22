*This activity has been created as part of the 42 curriculum by mquaibl.*

# FT_PRINTF

## Description

This project recreates a part of the standard C function `printf`. Its goal is to learn variadic functions, format parsing, number conversion, and error handling.

The function writes to standard output and returns the number of bytes printed, or `-1` on error. The project creates a static library named `libftprintf.a`.

### Supported conversions

| Specifier | Description | Argument type |
|---|---|---|
| `%c` | Character | `int` |
| `%s` | String | `char *` |
| `%p` | Pointer address | `void *` |
| `%d`, `%i` | Signed decimal integer | `int` |
| `%u` | Unsigned decimal integer | `unsigned int` |
| `%x` | Lowercase hexadecimal | `unsigned int` |
| `%X` | Uppercase hexadecimal | `unsigned int` |
| `%%` | Percent sign | No argument |

## Instructions

### Build the library

```bash
make
```

This creates `libftprintf.a` in the project directory using `ar`.

```bash
make clean   # Remove object files
make fclean  # Remove object files and the library
make re      # Rebuild the library
```

### Use the library

Include `ft_printf.h` in your C program.

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s! Number: %d, hex: %x\n", "42", -42, 255u);
    return (0);
}
```

To try this example, create a temporary `test.c` file yourself. Neither `test.c` nor the generated `test` executable is included in the repository. Build the library, then compile and run the example:

```bash
make
cc -Wall -Wextra -Werror test.c libftprintf.a -o test
./test
```

When finished, remove the temporary files you created:

```bash
rm -f test.c test
```

### Test with the included main

A commented test `main` is available at the end of `ft_printf.c`. It uses one simple example with all nine required conversions, a real pointer, signed and unsigned integers, and hexadecimal values. It displays the output of both functions and checks their return values. For more complete testing, also test empty strings, NUL characters, null pointers, integer limits and write failures.

To use it, temporarily uncomment that test block in your local copy, then compile and run it. The compiler creates the `test` executable; it is not a file you need to download:

```bash
cc -Wall -Wextra -Werror ft_printf.c ft_output.c ft_numbers.c ft_pointer.c -o test
./test
```

After testing, restore the comments in `ft_printf.c` and remove the generated executable:

```bash
rm -f test
```

Do not leave an active test `main` in the library or commit temporary test files or executables. `make fclean` removes the object files and `libftprintf.a`, not the test executable.

### Check the Norm

```bash
norminette
```

## Project structure

| File | Role |
|---|---|
| `ft_printf.c` | Variadic arguments, format parsing and conversion dispatch |
| `ft_output.c` | Character and string output |
| `ft_numbers.c` | Signed integers and generic number conversion |
| `ft_pointer.c` | Pointer addresses |
| `ft_printf.h` | Function prototypes, types and digit alphabets |
| `Makefile` | Build and cleaning rules |

## Algorithm and data structures

### Format parsing

The format string is read from left to right with a pointer. Ordinary characters are printed directly. A percent sign selects a conversion through `handle_format`.

A `va_list` gives access to the variable arguments in order. The parser and dispatcher receive its address so that they work with the same argument list. `ft_printf` calls `va_end` after parsing, even if a helper returns an error.

### Number conversion

A single recursive function, `ft_putnbr_base`, is shared by decimal and hexadecimal conversions. Division moves to the higher digits, and the remainder selects a character from the digit alphabet. The digits are printed in the correct order when the recursive calls return.

For signed integers, the negative sign is printed first. The magnitude is calculated using unsigned arithmetic to avoid signed overflow with `INT_MIN`.

Pointer values are converted to `uintptr_t` and printed in lowercase hexadecimal after the `0x` prefix.

### Error handling

Each output helper returns a byte count or `-1`. Its result is checked before it is added to the total. The parser checks against `INT_MAX` to avoid signed overflow.

### Why this design?

The format string, the `va_list`, a byte counter and constant digit alphabets are sufficient for the required conversions. Recursion uses the call stack for the digits. No dynamic allocation, linked list or output buffer is needed.

This design keeps parsing and output separate, reduces duplicate code and allows new number bases to be added with small changes. For a format string of length F and P printed bytes, the running time is O(F + P). The recursive stack grows with the number of digits.

### Platform and scope

The implementation follows the usual Linux glibc display of null strings as `(null)` and null pointers as `(nil)`. These representations are implementation choices; the C standard does not guarantee both of them.

The project implements the mandatory conversions, without flags, field width or precision. A null format, an unsupported conversion or a trailing percent sign returns `-1` as a defensive choice. Passing missing arguments or arguments of the wrong type is undefined behavior.

## Development approach

The project was built step by step, starting with basic text output and then adding variadic arguments, character and string conversions, signed numbers, error handling, generic base conversion and pointers. The Git history shows this progression.

## Resources

- [printf — Linux manual](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg — Variadic functions](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [write — Linux manual](https://man7.org/linux/man-pages/man2/write.2.html)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- [42 Norminette](https://github.com/42School/norminette)
- [printfTester](https://github.com/Tripouille/printfTester) — optional community tests

### AI Usage

I used AI as a learning and review tool throughout this project:

- To study variadic functions, argument types, number systems, recursion, pointers and error handling.
- To explore algorithms, code examples and a reference implementation, and understand the reasons behind the design choices.
- To review my Git commits, identify bugs, discuss corrections and improve the code step by step.
- To prepare and run tests for output, return values, edge cases and write failures.
- To assist with the unsigned-character correction, the test example, documentation and preparation for peer evaluation.
