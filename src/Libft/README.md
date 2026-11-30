## Description

Libft is my first own C library. The goal is to re-implement standard libc functions and build a set of general-purpose functions that I can reuse in my future 42 projects.

The library, `libft.a`, is built with `ar` and is made of the following files, all at the root of the repository:

- **`Makefile`**: compiles the sources with `cc -Wall -Wextra -Werror` and creates `libft.a`. It contains the rules `$(NAME)`, `all`, `clean`, `fclean` and `re`, and does not relink unnecessarily.
- **`libft.h`**: the header file. It contains the prototypes of all the functions and the declaration of the `t_list` structure used by the linked list functions.
- **`ft_*.c`**: the source files, one per function, split in three parts:
  - **Libc functions**: `ft_` versions of `isalpha`, `isdigit`, `isalnum`, `isascii`, `isprint`, `strlen`, `memset`, `bzero`, `memcpy`, `memmove`, `strlcpy`, `strlcat`, `toupper`, `tolower`, `strchr`, `strrchr`, `strncmp`, `memchr`, `memcmp`, `strnstr`, `atoi`, `calloc`, `strdup`.
  - **Additional functions**: `ft_substr`, `ft_strjoin`, `ft_strtrim`, `ft_split`, `ft_itoa`, `ft_strmapi`, `ft_striteri`, `ft_putchar_fd`, `ft_putstr_fd`, `ft_putendl_fd`, `ft_putnbr_fd`.
  - **Linked list functions** (using `t_list`): `ft_lstnew`, `ft_lstadd_front`, `ft_lstsize`, `ft_lstlast`, `ft_lstadd_back`, `ft_lstdelone`, `ft_lstclear`, `ft_lstiter`, `ft_lstmap`.

## Instructions

Compile the library from the root of the repository:

```bash
make        # build libft.a
make clean  # remove object files
make fclean # remove object files and libft.a
make re     # rebuild everything
```

Use it in your own program:

```c
#include "libft.h"
```

```bash
cc -Wall -Wextra -Werror main.c libft.a -o program_name
```

## Resources

- `man` pages of the re-implemented functions
