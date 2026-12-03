*This project has been created as part of the 42 curriculum by stehoffm.*

# ft_printf

## Description

A small implementation of `printf` that handles `%c`, `%s`, `%p`, `%d`, `%i`,
`%u`, `%x`, `%X`, and `%%`. It reads arguments with `va_list`, scans the format
string left to right, and sends each supported conversion to its own helper.
The return value counts bytes printed, including an embedded NUL from `%c`.

This is a subset of libc `printf`: it does not implement width, precision, flags
or length modifiers. A null pointer prints `(nil)` and returns 5 in this
snapshot. This is intentionally tested as a project behavior; macOS libc may
print `0x0` for the same input.

## Instructions

From this folder, run `make` to build `libftprintf.a`. The Makefile builds the
sibling [Libft](../libft/README.md) if needed and includes it in the resulting
archive. Save this as `example.c`:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("%s: %d / %x\n", "values", 42, 42u);
    return 0;
}
```

```sh
mkdir -p .build
cc -Wall -Wextra -Werror -Iinclude example.c libftprintf.a -o .build/printf_example
./.build/printf_example  # prints values: 42 / 2a
```

Run `NO_COLOR=1 make test` for byte and return-count checks, including integer
boundaries, embedded NUL, adjacent conversions and null values. Run
`make fclean` to remove this project's build outputs; run it at the repo root
to clean the shared Libft too.

## Resources

- [C variadic functions](https://en.cppreference.com/w/c/variadic.html)
- System manual pages `man 3 printf` and `man 2 write`

This portfolio adaptation uses one shared Libft and preserves the formatter's
original null-pointer behavior.
