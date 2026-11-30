*This project has been created as part of the 42 curriculum by sel-kelk.*

# ft_printf

## Description

`ft_printf` re-implements the C function `printf()` as a static library,
`libftprintf.a`. The goal is to learn how variadic functions work
(`<stdarg.h>`).

```c
int	ft_printf(const char *format, ...);
```

It writes to the standard output with `write()` and returns the number of
characters printed. Unlike the real `printf`, it does not manage a buffer:
each character is written directly.

Supported conversions: `%c` `%s` `%p` `%d` `%i` `%u` `%x` `%X` `%%`
(a `NULL` string prints `(null)` and a `NULL` pointer prints `(nil)`).

## Instructions

```sh
make          # builds libftprintf.a at the root of the repository
make clean    # removes the object files
make fclean   # removes the object files and libftprintf.a
make re       # fclean, then make
```

To use it, include `ft_printf.h` and link the library:

```sh
cc main.c libftprintf.a -o test
```

## Algorithm and data structures

`ft_printf` makes a single pass over the format string: `va_start`, then
each character is read in turn. A normal character is written as it is. A
`%` selects a conversion, and a dispatcher calls the matching printing
function. At the end, `va_end` is called and the counter is returned.

Choices and why:

- **Dispatcher:** one small function per conversion keeps every function
  within the Norm limits and makes a new conversion easy to add.
- **Argument types:** `va_arg` uses the type actually passed after the default
  argument promotions: `int` for `%c`, `%d`, `%i` (a `char` is promoted to
  `int`), `unsigned int` for `%u`, `%x`, `%X`, `char *` for `%s` and
  `void *` for `%p`. The `va_list` is passed by pointer, so the cursor
  advances in the caller too.
- **Counter:** an `int` passed by pointer to every printing function, which
  increments it after each `write`. The returned value is always exact.
- **Numbers:** a recursive function prints the higher digits first
  (`n / base`, then `n % base`). A digit string selects the base and the
  case, so there is no buffer, no allocation and no leak. Signed values are
  converted to `long` before being negated, so `INT_MIN` works, and `%p`
  converts the pointer to `unsigned long` so a 64-bit address fits.

## Resources

- `man 3 printf`, `man 3 stdarg`, `man 2 write`, `man 1 ar`
- cppreference, variadic arguments: https://en.cppreference.com/w/c/variadic
- The 42 Norm

**Use of AI:** an AI assistant (Claude) was used for learning (variadic
functions, argument promotions, `va_list` on x86-64).
