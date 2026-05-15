*This project has been created as part of the 42 curriculum by loandria.*

# get_next_line

## Description
`get_next_line` is a 42 project where the goal is to implement a C function that reads a file descriptor line by line.

Required prototype:

```c
char *get_next_line(int fd);
```

Expected behavior:
1. Return the next line on each call.
2. Include `\n` in the returned line when it exists in the stream.
3. Return `NULL` at end of file or on error.
4. Keep unread data between calls so the function can continue exactly where it stopped.

Learning objectives:
1. Understand how `read(2)` behaves with partial reads.
2. Practice strict dynamic memory management in C.
3. Build a robust parsing flow for edge cases (EOF, invalid file descriptors, very large lines, different buffer sizes).

## Project Scope
This repository includes:
1. Mandatory version:
   `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`
2. Bonus version:
   `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`

## API Contract
### Input
1. `fd` must be a valid readable file descriptor.
2. `BUFFER_SIZE` is defined at compile time (`-D BUFFER_SIZE=...`) and must be greater than `0`.

### Output
1. Returns a dynamically allocated string containing the next line.
2. Returns `NULL` when EOF is reached and no line remains.
3. Returns `NULL` when `read` fails.
4. Returns `NULL` when an allocation fails.

### Memory Ownership
1. The caller owns each returned line and must `free()` it.
2. Internal static storage is managed entirely by `get_next_line`.

## Detailed Algorithm and Justification
The implementation is based on a static persistent buffer called `stash`.
`stash` stores data already read from `fd` but not yet returned as a full line.

### Per-call workflow
1. Validate arguments and descriptor:
check `fd`, `BUFFER_SIZE`, and `read(fd, 0, 0)`.
2. Read loop:
allocate a temporary buffer of size `BUFFER_SIZE + 1`;
read from `fd`;
append read data to `stash`;
stop when a newline appears in `stash` or when `read` returns `0`.
3. Extract the line:
if newline exists, return data from index `0` to `\n` included;
otherwise return the full `stash` (last line without trailing newline).
4. Update `stash`:
keep only bytes after the extracted newline;
set `stash` to `NULL` when no remaining bytes exist.
5. Error handling:
release all allocations made in the current path;
reset static state when needed to avoid dangling pointers.

### Why this algorithm
1. It directly matches the project rule: one line per call.
2. It handles arbitrary line length independently of `BUFFER_SIZE`.
3. It provides explicit ownership boundaries, which reduces memory bugs.
4. It stays readable and verifiable for peer evaluation and correction.

### Memory-safety invariants
1. Every allocation is checked before use.
2. Freed pointers are never reused.
3. On critical failures, internal state is cleaned to prevent invalid reads on later calls.

### Complexity
1. Time:
overall read cost is linear in file size;
string concatenations may increase cost on huge lines with very small `BUFFER_SIZE`.
2. Space:
proportional to the current buffered line plus unread remainder.

## Instructions
### Prerequisites
1. C compiler (`cc` or `gcc`).
2. 42 flags: `-Wall -Wextra -Werror`.

### Compile mandatory
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Compile bonus
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

### Run
```bash
./gnl
```

### Try different `BUFFER_SIZE` values
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c -o gnl_bs1
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl_bs42
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1000000 get_next_line.c get_next_line_utils.c main.c -o gnl_bs1m
```

## Usage Example
```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char *get_next_line(int fd);

int main(void)
{
	int		fd;
	char	*line;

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

## Test Strategy
### Functional tests
1. Empty file.
2. File containing only `\n`.
3. File without trailing newline.
4. Multiple lines with and without final newline.
5. Very long lines.
6. Repeated calls until EOF.
7. Invalid and closed file descriptors.

### Memory tests
1. Valgrind:
```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```
2. AddressSanitizer:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl_asan
ASAN_OPTIONS=detect_leaks=0 ./gnl_asan
```

### External tester (Tripouille)
```bash
git clone https://github.com/Tripouille/gnlTester.git
cd gnlTester
make m
```

## Known Limits
1. With `BUFFER_SIZE=1`, very large lines can be slower due to repeated concatenations.
2. More advanced growth strategies can improve performance, but they are outside the minimal educational scope.

## Resources
Classic references:
1. Official 42 subject for `get_next_line` (intra/PDF).
2. `man 2 read`
3. `man 3 malloc`
4. `man 3 free`
5. `man 2 open`
6. `man 2 close`
7. https://github.com/Tripouille/gnlTester
8. https://en.cppreference.com/w/c

## AI Usage Disclosure
1. AI was used to suggest safer ownership and error-handling patterns.
2. AI was used to help draft and improve documentation.
3. Final code behavior was validated with compilation, memory tooling, and tester-based checks.
