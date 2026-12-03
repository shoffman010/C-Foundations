*This project has been created as part of the 42 curriculum by stehoffm.*

# get_next_line

## Description

`get_next_line(fd)` returns one allocated line per call, including its newline
when present. It reads in chunks and keeps bytes after a newline in a static
stash so the next call can continue from where the previous one stopped. The
caller frees each returned line. A final line without a newline is still
returned; `NULL` signals EOF, an invalid descriptor, or an error.

This implementation has one shared stash, so read one stream to exhaustion
before starting another. It is not designed for interleaved descriptors or
binary input containing NUL bytes.

## Instructions

Run `make` in this folder to build `libgnl.a`. Save this as `example.c`:

```c
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    char *line;

    while ((line = get_next_line(STDIN_FILENO)) != NULL)
    {
        fputs(line, stdout);
        free(line);
    }
    return 0;
}
```

```sh
mkdir -p .build
cc -Wall -Wextra -Werror -I. example.c libgnl.a -o .build/read_lines
printf 'first\nsecond\n' | ./.build/read_lines
```

The example prints both lines. Run `make test` to check empty input, an empty
line, a final line without a newline, repeated EOF and an invalid descriptor
at buffer sizes 1, 42 and 10,000. Run `make fclean` to remove build outputs.

## Resources

- System manual pages `man 2 read` and `man 3 malloc`
- The source in [get_next_line.c](get_next_line.c) shows how the stash is
  consumed and updated between calls.
