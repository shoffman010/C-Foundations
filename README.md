# C Foundations

Three 42 projects that build on one another: start with byte-level memory and
ownership, use those utilities to format variable arguments, then maintain
state across repeated calls to read a stream.

| Project | What it demonstrates | Design to look at |
| --- | --- | --- |
| [Libft](libft/README.md) | C strings, memory, allocation and linked lists | `ft_memmove` handles overlapping ranges, and the list API separates node ownership from its payload. |
| [ft_printf](ft_printf/README.md) | Variadic arguments and output formatting | A left-to-right parser dispatches conversion specifiers and counts the bytes written. It reuses the sibling Libft instead of maintaining a second copy. |
| [get_next_line](get_next_line/README.md) | Buffered I/O and state that survives across calls | Each call returns one line and saves any unread bytes for the next call. This version supports one active stream at a time. |

## Build and test

You need a C compiler, `make`, `ar`, and a POSIX system such as macOS or Linux.
From the repository root:

```sh
make          # Build libft.a, libftprintf.a and libgnl.a in their project folders
make test     # Run all three project test targets
make fclean   # Remove compiled objects, archives and test executables
```

Each project README has an example you can compile and run. The projects are
separate libraries, not one library to link all at once; some helper names
overlap. The tests cover memory and list operations, formatting output and
return counts, and line reading at three buffer sizes. They are focused checks,
not a claim of full libc equivalence or support for interleaved input streams.

This is a source-only portfolio snapshot. The original course repositories
remain private because they also contain coursework and local development
material. This repository excludes their history, subject PDFs, unrelated
exercises and generated files.
