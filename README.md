*This project has been created as part of the 42 curriculum by ahusaino.*

# get_next_line

## Description
`get_next_line` is a function written in C that reads a text file accessible via a file descriptor, returning one line at a time until the end of the file (EOF) or an error occurs. 

The primary goal of this project is to introduce and master the concept of **static variables** in C, optimize memory management (allocation and freeing), and implement structured data handling for efficient file reading without relying on forbidden functions like `lseek`.

---

## Instructions

### Compilation
The function is designed to be compiled alongside test files or a `main.c` function. You can specify a custom buffer size during compilation using the `-D BUFFER_SIZE=n` flag.

```bash
# Compilation example (Mandatory):
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Execution Example
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	main(int argc, char **argv)
{
	int		fd;
	char	*line;
	int		line_count;
	
	fd = 0;
	if (argc == 2)
	{
		fd = open(argv[1], O_RDONLY);
		if (fd < 0)
		{
			perror("Fehler beim Oeffnen der Datei");
			return (1);
		}
	}
	line_count = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("[%02d] %s", line_count, line);
		free(line);
		line_count++;
	}
	if (fd > 2)
		close(fd);
	return (0);
}
```

---

## Algorithm & Technical Choices

### Why Structs?
Following discussions and peer exchanges, the implementation shifted toward using **`struct` data structures**. 
* **State Encapsulation:** A dedicated structure helps bundle buffer data, line parsing offsets, and file descriptor contexts together cleanly.

### Algorithm Breakdown
1. **Read & Accumulate:** The function reads from the file descriptor using chunks defined by `BUFFER_SIZE` into a temporary buffer until a newline character (`\n`) or EOF is detected.
2. **Buffer Stashing:** Chunks are continuously appended to a dynamically allocated static repository (or managed within the struct).
3. **Line Extraction:** Once a `\n` is found or EOF is reached, the exact line (including the `\n` if present) is extracted and allocated for the return value.
4. **Trimming the Static Buffer:** The static stash/struct is updated to remove the extracted line, preserving any leftover characters for the next call to `get_next_line()`.
5. **Clean Memory Deallocation:** All intermediate memory buffers are systematically freed to ensure zero memory leaks.

---

## Resources

### References
* **Static Variables in C:** [GeeksforGeeks - Static Variables in C](https://www.geeksforgeeks.org/c/static-variables-in-c/)
* **Memory Allocation:** [Understanding Memory Allocated at Declaration](https://chessman7.substack.com/p/understanding-memory-allocated-at)
* **C Structs:** (but decided against structs) [W3Schools C Structs Guide](https://www.w3schools.com/c/c_structs.php)

### AI Usage
* **Concept Clarification:** AI was used as a reference to clarify specific theoretical aspects of memory layout (stack vs. data segment for static variables) and to formulate the structure of this README.
* **Peer-First Approach:** All structural changes (e.g., migrating to structs) and core logic design were derived through direct peer discussion and hands-on debugging rather than generating full solutions with AI tools.
