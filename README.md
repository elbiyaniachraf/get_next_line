*This project has been created as part of the 42 curriculum by ael-biya.*

# Get Next Line

## Description

**Get Next Line** is a project from the 42 curriculum. The goal is to create a function that reads a file or input one line at a time.

The function `get_next_line()` returns one line each time it is called. It keeps the remaining text so that the next call can continue reading from where the previous call stopped.

The project helps us understand file reading, file descriptors, static variables, and dynamic memory allocation in C.

The function prototype is:

```c
char *get_next_line(int fd);
```

It returns the next line, including the newline character (`\n`) if present. It returns `NULL` when there is nothing more to read or when an error occurs.

### Project structure

| File | Role |
|---|---|
| `get_next_line.h` | Header for the mandatory part |
| `get_next_line.c` | Main function and reading logic |
| `get_next_line_utils.c` | String utility functions |
| `get_next_line_bonus.h` | Header for the bonus part, including `BUFFER_SIZE` and `FD_MAX` |
| `get_next_line_bonus.c` | Main function and reading logic for multiple file descriptors |
| `get_next_line_utils_bonus.c` | String utility functions for the bonus part |

## Instructions

### Compilation

The project is compiled with `cc` and the flags `-Wall -Wextra -Werror`.

**Mandatory part:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Bonus part:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl
```

`BUFFER_SIZE` defines how many characters are read at a time by each call to `read()`.

Its default value is `42`, but it can be changed during compilation.

The bonus header also defines `FD_MAX`, with a default value of `1024`.

### Usage

Include the header in your code:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

Compile and run:

```bash
./gnl
```

The `main.c` file is only used for testing. You can create your own main function to test the function with different files.

## Technical choices and algorithm

### Static variable

The mandatory part uses a static pointer called `saved`.

A static variable keeps its value between function calls. This allows `get_next_line()` to remember the text that has been read but not yet returned.

### Reading the input

`ft_read()` uses the `read()` function to read `BUFFER_SIZE` characters at a time.

It joins the new data with the previously saved text until it finds a newline character (`\n`) or reaches the end of the file.

### Extracting a line

`ft_line()` creates a new string containing the next line.

It copies characters from `saved` until it reaches a newline character or the end of the string. If a newline exists, it is included in the returned line.

### Saving the remaining text

`ft_rest()` keeps the text that comes after the returned line.

It creates a new string containing the remaining characters, then frees the old `saved` string.

This remaining text will be used during the next call to `get_next_line()`.

### Bonus: Multiple file descriptors

The bonus part allows `get_next_line()` to handle multiple file descriptors at the same time without mixing their contents.

Instead of using one static pointer, it uses a static array:

```c
static char *saved[FD_MAX];
```

Each file descriptor has its own position in the array.

For example:

- `saved[3]` stores the remaining text for file descriptor `3`.
- `saved[4]` stores the remaining text for file descriptor `4`.
- `saved[5]` stores the remaining text for file descriptor `5`.

This allows the function to switch between different files and continue reading each one from where it stopped.

### FD_MAX

`FD_MAX` defines the size of the static array.

In this project, its default value is `1024`.

The function checks that the file descriptor is not negative and is smaller than `FD_MAX` before using it as an array index.

This means the implementation accepts file descriptor indexes from `0` to `1023`.

### Why these choices

- **Static variable:** keeps the remaining text between function calls.
- **Static array:** allows the bonus part to manage multiple file descriptors independently.
- **BUFFER_SIZE:** allows the function to read data in chunks instead of reading the entire file at once.
- **Dynamic memory allocation:** allows strings to grow depending on the amount of data read.
- **Separate functions:** makes the code easier to understand by separating reading, extracting a line, and saving the remaining text.

## Resources

### References

- 42 subject of the project: `Get Next Line`.
- `man 2 read`: documentation of the `read()` function.
- `man 2 open`: documentation of the `open()` function.
- `man 2 close`: documentation of the `close()` function.
- `man 3 malloc`: documentation of dynamic memory allocation.
- `man 3 free`: documentation of memory deallocation.
- C documentation: https://en.cppreference.com/w/c

### AI Usage

AI was used as a learning assistant during this project:

* To understand file descriptors and how the `read()` function works.
* To understand static variables and how they keep their values between function calls.
* To understand dynamic memory allocation and memory management.
* To check possible test cases and edge cases.
* To review parts of the code and understand possible errors.

All explanations and suggestions were reviewed to improve my understanding of the project and its implementation.