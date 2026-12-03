*This project has been created as part of the 42 curriculum by stehoffm.*

# Libft

## Description

A static C library that reimplements common libc functions and adds utilities
for strings, file descriptors, and singly linked lists. The public declarations
are in [libft.h](libft.h).

- **Memory and strings:** search, copy, compare and allocate. For example,
  `ft_memmove` handles overlapping ranges that `ft_memcpy` does not.
- **Utilities:** split, trim, join and slice strings; format integers; and write
  to file descriptors.
- **Lists:** create, traverse and remove `t_list` nodes. When a list operation
  takes a deletion callback, that callback determines how the payload is freed.

## Instructions

From this folder, run `make` to build `libft.a`. Save this as `example.c`:

```c
#include "libft.h"
#include <stdio.h>

int main(void)
{
    printf("%zu\n", ft_strlen("Libft"));
    return 0;
}
```

```sh
mkdir -p .build
cc -Wall -Wextra -Werror -I. example.c libft.a -o .build/libft_example
./.build/libft_example  # prints 5
```

Run `make test` for a
smoke test of strings, overlapping copies, split output and list operations.
`make clean` removes object files, `make fclean` also removes the archive and
test executable, and `make re` rebuilds the archive. The default build includes
the list functions.

## Resources

- System manual pages for libc behavior, including `man 3 memmove`.
- [CS50](https://cs50.harvard.edu/x/) for linked lists and
  [Makefile Tutorial](https://makefiletutorial.com/) for build rules.

I used small C tests and community Libft testers to check edge cases. I used
ChatGPT to study byte-wise memory operations and overlapping copies, and AI
assisted with a separate test harness and this README.
