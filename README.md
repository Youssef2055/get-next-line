*This project has been created as part of the 42 curriculum by yobelkha.*

# get_next_line

## Description

**get_next_line** is a project from the 42 curriculum that introduces file handling and static variables in C.

The goal of this project is to create a function called `get_next_line()` that reads a file descriptor and returns one line at a time.

The function reads from a file until it encounters a newline character (`\n`) or reaches the end of the file (EOF).

Instead of reading the entire file at once, `get_next_line()` reads data in chunks using a configurable `BUFFER_SIZE`, allowing it to handle files of different sizes efficiently.

### Main objectives

- Understand file descriptors.
- Learn how to use the `read()` system call.
- Understand static variables and their lifetime.
- Manage dynamic memory allocation using `malloc()` and `free()`.
- Handle different file-reading situations, including EOF and lines without a trailing newline.
- Work with strings and memory management in C.

### Features

- Reads one line at a time.
- Supports different `BUFFER_SIZE` values.
- Handles lines longer than the buffer size.
- Handles the last line even when it does not end with `\n`.
- Preserves unread data between function calls.
- Bonus implementation supports multiple file descriptors simultaneously.

## Instructions

### Requirements

- GCC or CC compiler.
- Standard C library.
- A Unix-like operating system.

### Compilation

The project does not include a Makefile.

You can compile the mandatory part using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Note:** The current `get_next_line.c` contains a testing `main()` function. For the 42 submission, remove this testing function and put your test code in a separate `main.c` file.

You can change the buffer size during compilation:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution

Run the compiled program:

```bash
./gnl
```

The function receives a file descriptor:

```c
char *get_next_line(int fd);
```

Example of usage:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
```

## Algorithm

### General approach

The algorithm uses a static variable to preserve the remaining data between function calls.

The reading process is divided into three main steps:

**1. Reading data — `read_into_buf()`**

- Allocate a temporary buffer of `BUFFER_SIZE + 1` bytes.
- Use `read()` to read data from the file descriptor.
- Continue reading while no newline is found and the file has not reached EOF.
- Append the newly read data to the existing buffer using `ft_strjoin()`.

**2. Extracting the line — `extract_line()`**

- Search for the first newline character.
- Extract characters from the beginning of the buffer.
- Include the newline character if it exists.
- If there is no newline, return the remaining content when EOF is reached.

**3. Cleaning the buffer — `clean_buf()`**

- Find the position of the first newline.
- Extract the remaining characters after that newline.
- Free the old buffer.
- Keep the remaining content for the next function call.

### Algorithm flow

```text
        get_next_line(fd)
                |
                v
        Read data from fd
                |
                v
       Is there a newline?
          /          \
        No            Yes
        |              |
        v              |
    Read more          |
        |              |
        +--------------+
                |
                v
        Extract the line
                |
                v
       Save remaining data
                |
                v
        Return the line
                |
                v
       Next function call
```

### Why this algorithm?

I chose this approach because it separates the reading, extraction, and memory-cleaning operations into different functions.

Using a static variable makes it possible to preserve unread characters between calls without reading the same data again.

Using dynamic memory allocation allows the buffer to grow when a line is longer than `BUFFER_SIZE`.

This approach also makes the implementation easier to understand, maintain, and debug.

### Bonus part

The bonus implementation extends the mandatory version to support multiple file descriptors.

Instead of using one static pointer:

```c
static char *str;
```

The bonus version uses an array of static pointers:

```c
static char *str[MAX_FD];
```

Each file descriptor has its own buffer, allowing the function to maintain independent reading states for multiple files.

The current implementation defines:

```c
#define MAX_FD 1024
```

## Resources

The following resources were useful for understanding the concepts behind this project:

- [42 Get Next Line Subject](https://github.com/42School/42cursus)
- [Linux read() manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux open() manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [Linux close() manual](https://man7.org/linux/man-pages/man2/close.2.html)
- [GNU C Library Documentation](https://www.gnu.org/software/libc/manual/)

### AI Usage

AI tools (ChatGPT) were used as learning and development assistance during this project.

They were used for:

- Understanding the requirements and objectives of Get Next Line.
- Explaining static variables, file descriptors, and the `read()` function.
- Understanding dynamic memory allocation and memory management.
- Discussing edge cases, including EOF and the last line without a newline.
- Helping identify potential bugs and understand how to test the implementation.
- Assisting with the organization and documentation of this README.

AI was used as a learning aid. Understanding, reviewing, and validating the implementation remains the responsibility of the student.

---

**Author:** yobelkha  
**School:** 1337 / 42 Network  
**Project:** get_next_line