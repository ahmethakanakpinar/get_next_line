*This project has been created as part of the 42 curriculum by aakpinar.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor line by line. Each
call returns the next line:

```c
char	*get_next_line(int fd);
```

- The returned line ends with `\n`, except the last line of a file that does not
  end with one.
- The function returns `NULL` when there is nothing left to read, or if an error
  occurs.
- The line is allocated with `malloc()`: the caller has to `free()` it.

It works with files, the standard input, pipes and terminals, and with any
positive `BUFFER_SIZE`. The only external functions are `read()`, `malloc()` and
`free()`.

The goal of the project is to learn how static variables work in C: from one call
to the next, the function has to remember what it has already read but not
returned yet.

The bonus part reads several file descriptors at the same time, with a single
static variable.

| Mandatory | Bonus | Content |
|---|---|---|
| `get_next_line.c` | `get_next_line_bonus.c` | `get_next_line()` and the functions that find and extract a line |
| `get_next_line_utils.c` | `get_next_line_utils_bonus.c` | the helper functions |
| `get_next_line.h` | `get_next_line_bonus.h` | the structure, the prototypes and the default `BUFFER_SIZE` |

## Instructions

The project is not a program or a library: its files are compiled together with
the program that uses them. For example, with this `main.c`:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	char	*line;
	int		fd;

	fd = open("example.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

```sh
printf 'first line\n\nlast line' > example.txt
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o example
./example
```

```
[first line
][
][last line]
```

`-D BUFFER_SIZE=n` sets the number of bytes asked from each `read()`. It is
optional: the default value is 42.

For the bonus part, include `get_next_line_bonus.h` and compile the `_bonus`
files instead:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o example
```

## Algorithm

### The stash

`read()` gives blocks of `BUFFER_SIZE` bytes, and a block rarely stops exactly at
the end of a line. What comes after the `\n` belongs to the next lines, so it has
to be kept for the next calls. It is kept in a *stash*:

```c
typedef struct s_stash
{
	char	*data;
	char	*rest;
	size_t	len;
	size_t	room;
}	t_stash;
```

| Field | Meaning |
|---|---|
| `data` | the allocated block of memory |
| `rest` | where the text that has not been returned yet starts, inside `data` |
| `len` | the length of that text |
| `room` | the free space left after it |

The only static variable is `static t_stash stash[MAX_FD]`: one stash for each
file descriptor.

### The steps of a call

1. `find_line()` looks for a `\n` in the stash. If there is none, `fill_stash()`
   reads `BUFFER_SIZE` more bytes and the search continues from where it stopped,
   until a `\n` or the end of the file is reached.
2. `extract_line()` copies the line into a new string of the right size, and
   moves `rest` to the start of the next line.
3. If the stash is now empty, or if an error occurred, `clear_stash()` frees it.

### Why this algorithm

- **It reads as little as possible.** `read()` is only used when the stash does
  not contain a complete line. The rest of the file waits for the next calls.
- **The buffer is on the heap.** With `BUFFER_SIZE=10000000`, a local array would
  not fit on the stack, which is usually limited to 8 MB.
- **The stash doubles its size when it is full.** With `BUFFER_SIZE=1`, copying
  the start of the line again after every `read()` would be very slow on long
  lines: the number of copies would grow with the square of the length. With
  doubling, it stays proportional to the length.
- **Nothing is shifted.** After a line is returned, only the pointer `rest`
  moves. With a very large `BUFFER_SIZE`, the text that is left does not have to
  be copied again for every line.
- **An array instead of a linked list.** The file descriptor is the index: its
  stash is found directly, and two descriptors can never be mixed up.
- **An error leaves nothing behind.** If `read()` or `malloc()` fails, the stash
  of that file descriptor is freed and the function returns `NULL`. The other
  descriptors are not affected. Every call starts with a `read()` of 0 bytes: it
  reads nothing, but it fails if the descriptor cannot be read anymore.
- **The two parts share the same code.** The mandatory part also keeps one stash
  for each file descriptor, so calling it with an invalid descriptor in the
  middle of a file does not lose any data.

### Limits

- File descriptors must be lower than `MAX_FD` (1024, the usual default limit of
  open files on Linux). The function returns `NULL` for the others.
- A file should be read until `NULL`. Otherwise, the lines left in the stash stay
  allocated, and they are returned first if the same descriptor number is used
  again for another file.

## Resources

- `man 2 read`, `man 2 open`, `man 3 malloc`
- [read(2), Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [cppreference: Storage duration](https://en.cppreference.com/w/c/language/storage_duration):
  how long static variables live
- [File descriptor](https://en.wikipedia.org/wiki/File_descriptor)
- [Dynamic array](https://en.wikipedia.org/wiki/Dynamic_array): why doubling the
  size is efficient
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html):
  how to check for memory leaks
