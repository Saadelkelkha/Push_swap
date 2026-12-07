# ft_dprintf

## Description

`ft_dprintf` re-implements the behavior of `printf()` with an additional file descriptor parameter.

The goal is to learn how variadic functions work (`<stdarg.h>`) and how to control output destinations using file descriptors and `write()`.

```c
int ft_dprintf(int fd, const char *format, ...);
```

It writes formatted output to the specified file descriptor using `write()` and returns the number of characters printed.

Unlike the real `printf`, it does not manage a buffer: each character is written directly.

## Supported conversions

- `%c` — character
- `%s` — string (`NULL` prints `(null)`)
- `%p` — pointer (`NULL` prints `(nil)`)
- `%d` / `%i` — signed integer
- `%u` — unsigned integer
- `%x` — lowercase hexadecimal
- `%X` — uppercase hexadecimal
- `%%` — literal percent sign

## Usage

Include `ft_printf.h` and link the static library:

```c
#include "ft_printf.h"

int main(void)
{
    ft_dprintf(1, "Hello from stdout\n");
    ft_dprintf(2, "Hello from stderr\n");
    ft_dprintf(2, "Number: %d\n", 42);
    return (0);
}
```

File descriptors:

| FD | Destination |
|---|---|
| `0` | Standard input |
| `1` | Standard output (`stdout`) |
| `2` | Standard error (`stderr`) |

## Compilation

```sh
make
make clean
make fclean
make re
```

The Makefile builds:

```text
libftdprintf.a
```

To link it:

```sh
cc main.c libftdprintf.a -o test
```

## Algorithm and data structures

`ft_dprintf` makes a single pass over the format string:

1. Initializes the variadic argument list using `va_start`.
2. Reads the format string character by character.
3. Sends normal characters directly to the output file descriptor.
4. When encountering `%`, calls `ft_check_print()` to identify the conversion.
5. Uses the appropriate printing function.
6. Calls `va_end()` and returns the total number of characters printed.

### Design choices

- **File descriptor:** Every printing function receives `fd`, allowing output to any valid file descriptor.
- **Dispatcher:** `ft_check_print()` handles conversion selection.
- **Variadic arguments:** `va_list` is passed by pointer so the argument cursor advances correctly.
- **Counter:** An integer passed by pointer tracks the number of printed characters.
- **Numbers:** Recursive functions print digits from most significant to least significant.
- **Memory:** No dynamic allocation is required.

## Resources

- `man 3 printf`
- `man 3 stdarg`
- `man 2 write`
- `man 1 ar`
- cppreference: Variadic arguments
- The 42 Norm

**Use of AI:** AI was used as a learning aid for understanding variadic functions, argument promotions, `va_list`, file descriptors, and implementation concepts.
