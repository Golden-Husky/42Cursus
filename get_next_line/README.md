*This project has been created as part of the 42 curriculum by rsangjan.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor one line at a time:

```c
char	*get_next_line(int fd);
```

Each call returns the next line. When there is nothing left to read, or when an error occurs, it returns `NULL`. The function works with regular files and with standard input.

The goal of the project is to learn how static variables keep data between function calls, while managing buffers and heap memory without leaks.

### Return value

| Situation | Returned value |
| --- | --- |
| A line was read | The line, including its `\n` |
| Last line of a file that does not end with `\n` | The line, without `\n` |
| End of file | `NULL` |
| Invalid `fd`, `read()` error, or failed allocation | `NULL` |

Each returned line is allocated with `malloc()`, so the caller must `free()` it.

Only the mandatory part is implemented. Reading from several file descriptors alternately is a bonus feature and is not supported.

## Project Structure

```text
get_next_line.c         Main function and its static helpers
get_next_line_utils.c   String helpers: ft_strlen, ft_strdup, ft_strchr, ft_strjoin
get_next_line.h         Prototypes and default BUFFER_SIZE
```

## Instructions

### Compilation

Compile the source files together with your own program:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```

`BUFFER_SIZE` is the number of bytes requested by each `read()`. The option can be left out, and the default value of 42 is used:

```bash
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o gnl
```

### Usage

Example `main.c`:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("sample.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Run it in a folder that contains a `sample.txt` file:

```bash
./gnl
```

To read from standard input, call `get_next_line(0)`.

## Algorithm

`read()` returns blocks of bytes, not lines. One block can stop in the middle of a line, or contain the end of one line and the start of the next. The function therefore keeps unread text in a static string called `stash`.

Each call follows these steps:

1. If `stash` does not exist yet, create it as an empty string.
2. `read_to_stash` reads blocks of up to `BUFFER_SIZE` bytes and appends them to `stash`, until `stash` contains a `\n` or the end of the file is reached.
3. `extract_line` copies the first line of `stash` into a new string. If `stash` is empty, there is no line left and the function returns `NULL`.
4. The text after that line becomes the new `stash`, ready for the next call.

A small helper, `free_both`, frees up to two strings and returns `NULL`, which keeps the error handling short.

Example with a file containing `AB\nCDEFG` and `BUFFER_SIZE=4`:

| Call | `stash` after reading | Returned line | `stash` kept |
| --- | --- | --- | --- |
| 1 | `AB\nC` | `AB\n` | `C` |
| 2 | `CDEFG` | `CDEFG` | (empty) |
| 3 | (empty) | `NULL` | freed |

### Why this algorithm

- **Static variable:** the subject forbids global variables and `lseek()`. A static variable keeps the leftover text between calls without either of them.
- **Reading only what is needed:** reading stops as soon as `stash` contains a `\n`, so the whole file is never loaded just to return one line. This also suits standard input, where the end may not be known yet.
- **Buffer on the heap:** the read buffer is allocated with `malloc()`. A very large `BUFFER_SIZE`, such as 10000000, could overflow the stack if the buffer were a local array.
- **Simple string operations:** joining and copying strings keeps the code short and easy to check. The cost is that `stash` is scanned and copied again for every `read()`, so a very long line with a very small `BUFFER_SIZE` is slower.

### Memory management

`stash` is freed and reset to `NULL` at the end of the file and after an error. Without the reset, the static variable would still point to freed memory on the next call. When a program stops calling the function before it returns `NULL`, the remaining `stash` is not freed.

## Resources

- [read(2) Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [open(2) Linux manual page](https://man7.org/linux/man-pages/man2/open.2.html)
- [malloc(3) Linux manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [C reference: storage duration and static variables](https://en.cppreference.com/w/c/language/storage_duration)
- [Valgrind quick start guide](https://valgrind.org/docs/manual/quick-start.html)

### AI usage

AI (Claude) was used as a tutor and reviewer during this project:

- **Learning:** explaining `read()`, pointers, `malloc()`/`free()`, and static variables.
- **`get_next_line.c`:** guiding the work step by step with hints, suggesting how to split the code into helper functions, and giving short code examples for some steps, such as saving the leftover text and using `free_both`. It also provided the test `main.c`.
- **Review and testing:** finding memory leaks, a double free, and a misplaced `read_to_stash` call, and running tests with Norminette, Valgrind, different `BUFFER_SIZE` values, and simulated `malloc()` failures.
- **Documentation:** drafting this README.

The author typed and assembled the code.
