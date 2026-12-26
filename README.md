# my_malloc - Custom Memory Allocator in C

A learning project implementing a simplified dynamic memory allocator in C using Linux memory-management interfaces.

The project explores how memory allocators obtain memory from the operating system, organize memory into blocks, allocate and release memory, handle fragmentation, and manage reallocation.

The allocator uses a fixed-size memory pool obtained through `mmap()` and manages allocations internally using block metadata, first-fit allocation, block splitting, and coalescing.

## 1. Project Overview

The objective of this project is to understand the internal mechanics of dynamic memory allocation by implementing a simplified version of the standard C memory allocation API.

The allocator provides four primary functions:

| Function | Description |
|---|---|
| `my_malloc()` | Allocates a block of memory. |
| `my_free()` | Marks an allocated block as available for reuse. |
| `my_calloc()` | Allocates memory and initializes it to zero bytes. |
| `my_realloc()` | Resizes an existing allocation while preserving its data. |

Additional functionality:

- Memory alignment.
- First-fit allocation.
- Block splitting.
- Block coalescing.
- In-place reallocation.
- Allocator state inspection.
- Memory pool cleanup.

**Current implementation:** A single fixed-size 64 KB memory pool.

## 2. Project Structure

```text
my_malloc/
│
├── build/
│
├── examples/
│   └── demo.c
│
├── include/
│   └── my_malloc.h
│
├── src/
│   └── my_malloc.c
│
├── tests/
│   ├── mmap_test.c
│   ├── sbrk_test.c
│   ├── test_aligned_pool.c
│   ├── test_alignment.c
│   ├── test_allocator.c
│   ├── test_basic.c
│   ├── test_block_pool.c
│   ├── test_calloc.c
│   ├── test_cleanup.c
│   ├── test_coalesce_order.c
│   ├── test_coalesce.c
│   ├── test_fragmentation_stress.c
│   ├── test_fragmentation.c
│   ├── test_free.c
│   ├── test_maps.c
│   ├── test_metadata.c
│   ├── test_pages.c
│   ├── test_pool.c
│   ├── test_realloc_edges.c
│   ├── test_realloc_inplace_split.c
│   ├── test_realloc_inplace.c
│   ├── test_realloc.c
│   ├── test_repeated.c
│   └── test_split.c
│
├── .gitignore
├── Makefile
└── README.md
```

### Directory descriptions

**`include/`**

Contains the public header file.

`my_malloc.h` declares the allocator API:

- `my_malloc()`
- `my_free()`
- `my_calloc()`
- `my_realloc()`
- `my_malloc_dump()`
- `my_malloc_cleanup()`

**`src/`**

Contains the allocator implementation.

`my_malloc.c` implements memory acquisition, block metadata, allocation, deallocation, splitting, coalescing, reallocation, statistics and cleanup.

**`tests/`**

Contains all experiments and functional tests developed throughout the project.

The exploratory experiments are intentionally retained to document the progression from understanding Linux memory management to implementing the allocator.

**`examples/`**

Contains `demo.c`, an application-level example demonstrating the public allocator API. 

demo.c: A standalone demonstration of the allocator's public API, including zero-initialized allocation, reallocation, ordinary allocation, deallocation, allocator-state inspection and cleanup.

**`build/`**

Contains generated executables produced by the Makefile. It can be regenerated using `make` and removed using `make clean`.

**`Makefile`**

Automates compilation, testing, sanitizer builds and cleanup.

**`.gitignore`**

Excludes generated executables and build artifacts from version control.

## 3. Allocator Architecture

### Memory acquisition

The allocator obtains a fixed 64 KB memory region using Linux `mmap()`.

```c
mmap(
    NULL,
    POOL_SIZE,
    PROT_READ | PROT_WRITE,
    MAP_PRIVATE | MAP_ANONYMOUS,
    -1,
    0
);
```

The returned region is managed internally.

### Block metadata

Each block contains:

| Field | Purpose |
|---|---|
| `size` | Aligned usable capacity. |
| `free` | Allocation status. |
| `next` | Pointer to the next block. |
| `requested_size` | Original requested allocation size. |

Conceptual layout:

```text
+----------------------+----------------------+
| Block metadata       | User memory          |
+----------------------+----------------------+
```

### Allocation strategy

The allocator uses first-fit searching to find the first available block large enough for a request.

Oversized blocks are split into allocated and free blocks.

When adjacent blocks become free, coalescing merges them into larger blocks.

### Reallocation

`my_realloc()` supports:

- Shrinking allocations without moving them.
- Growing into an adjacent free block.
- Splitting the remaining space after in-place growth.
- Allocating a replacement block and copying data when necessary.

## 4. Test Documentation

All test source files are retained in the repository.

They are divided into two groups.

### A. Operating-system and memory experiments

| Test file | Purpose |
|---|---|
| `mmap_test.c` | Initial experiment with obtaining anonymous memory mappings through `mmap()`. |
| `sbrk_test.c` | Investigates the traditional process heap boundary using `sbrk()`. |
| `test_basic.c` | Tests basic memory mapping, reading, writing and releasing memory. |
| `test_pages.c` | Investigates system page size and accesses individual pages in a mapping. |
| `test_maps.c` | Inspects process virtual memory mappings through `/proc/PID/maps`. |
| `test_pool.c` | Creates a 64 KB memory pool and tests its first and last bytes. |
| `test_metadata.c` | Experiments with structures, linked lists, structure sizes and padding. |
| `test_block_pool.c` | Places block metadata directly inside an OS-provided memory pool. |
| `test_aligned_pool.c` | Investigates aligned metadata offsets and payload addresses. |
| `test_split.c` | Demonstrates dividing a memory pool into two blocks with separate metadata. |

These experiments establish the foundation for the allocator implementation.

### B. Allocator functionality and regression tests

| Test file | Purpose |
|---|---|
| `test_allocator.c` | Tests basic allocation and multiple simultaneous allocations. |
| `test_free.c` | Tests deallocation and reuse of previously allocated memory. |
| `test_calloc.c` | Tests zero initialization and multiplication overflow protection. |
| `test_realloc.c` | Tests growing and shrinking allocations, NULL pointers and zero-size requests. |
| `test_realloc_edges.c` | Tests reallocation edge cases, address preservation and overflow handling. |
| `test_realloc_inplace.c` | Verifies growth into an adjacent free block without moving the allocation. |
| `test_realloc_inplace_split.c` | Tests in-place growth that leaves enough space for a new free block. |
| `test_coalesce.c` | Tests merging two adjacent free blocks. |
| `test_coalesce_order.c` | Tests merging multiple blocks freed in a non-sequential order. |
| `test_fragmentation.c` | Inspects allocator state before and after freeing selected blocks. |
| `test_fragmentation_stress.c` | Demonstrates external fragmentation and recovery through coalescing. |
| `test_repeated.c` | Tests repeated allocation, alternating deallocation, memory reuse and complete pool recovery. |
| `test_alignment.c` | Verifies pointer alignment for several C data types. |
| `test_cleanup.c` | Tests memory pool cleanup and successful allocator reinitialization. |

## 5. Development Environment

The project was developed using:

| Tool | Purpose |
|---|---|
| Windows with WSL | Hosting Linux |
| Fedora Linux 45 | Development environment |
| GCC | C compilation |
| GDB | Debugging |
| GNU Make | Build automation |
| Git | Version control |
| AddressSanitizer | Memory error detection |
| UndefinedBehaviorSanitizer | Undefined behavior detection |
| VS Code | Code editing |

The allocator uses Linux-specific interfaces, particularly `mmap()` and `munmap()`. It is not intended to compile unchanged as a native Windows application.

## 6. Building the Project

Clone the repository:

```bash
git clone <repository-url>
cd my_malloc
```

Build the registered test programs:

```bash
make
```

Run the registered test suite:

```bash
make test
```

Run sanitizer-enabled tests:

```bash
make sanitize
```

Remove generated binaries:

```bash
make clean
```

Rebuild:

```bash
make
```

Compiled executables are stored in `build/`.

### Running an individual test

For example:

```bash
./build/test_allocator
```

```bash
./build/test_fragmentation_stress
```

The early memory experiments are retained in `tests/` and can be compiled individually using GCC.

## 7. Sanitizer Testing

The project supports AddressSanitizer and UndefinedBehaviorSanitizer.

The Makefile uses:

```bash
-fsanitize=address,undefined
-fno-omit-frame-pointer
```

Run the sanitizer suite:

```bash
make sanitize
```

These tools help detect memory-access errors and undefined operations.

**Note:** The allocator manages individual blocks inside one larger `mmap()` region. Sanitizers do not automatically understand every internal allocation boundary. Passing sanitizer tests does not prove that all allocator-specific memory errors have been eliminated.

Explicit boundary and metadata-integrity tests are also necessary.

## 8. Public API Reference

### `my_malloc()`

```c
void *my_malloc(size_t size);
```

Allocates a block of memory.

Returns a pointer to usable memory or `NULL` if allocation fails.

Zero-size requests return `NULL` in this implementation.

### `my_free()`

```c
void my_free(void *ptr);
```

Marks a previously allocated block as available for reuse.

Adjacent free blocks are coalesced.

Passing `NULL` has no effect.

### `my_calloc()`

```c
void *my_calloc(size_t count, size_t size);
```

Allocates memory for an array and initializes the requested bytes to zero.

Checks multiplication overflow before calculating the total allocation size.

Returns `NULL` for zero-size requests or allocation failures.

### `my_realloc()`

```c
void *my_realloc(void *ptr, size_t new_size);
```

Resizes an existing allocation while preserving existing data.

Supports shrinking, in-place growth into an adjacent free block, and allocation-copy-free reallocation.

A NULL pointer behaves like a call to `my_malloc()`.

A zero-size request frees the existing allocation and returns `NULL`, according to this project's chosen policy.

### `my_malloc_dump()`

```c
void my_malloc_dump(void);
```

Prints the allocator's block list, allocation statuses, block sizes and aggregate free and allocated payload sizes.

### `my_malloc_cleanup()`

```c
void my_malloc_cleanup(void);
```

Releases the complete memory mapping and resets the allocator's internal state.

Only call this function when there are no outstanding allocations in use.

## 9. Example Usage

```c
#include <stdio.h>
#include "my_malloc.h"

int main(void)
{
    int *numbers = my_calloc(5, sizeof(int));

    if (numbers == NULL) {
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        numbers[i] = (i + 1) * 10;
    }

    for (int i = 0; i < 5; i++) {
        printf("%d\n", numbers[i]);
    }

    int *resized = my_realloc(numbers, 10 * sizeof(int));

    if (resized == NULL) {
        my_free(numbers);
        my_malloc_cleanup();
        return 1;
    }

    numbers = resized;

    my_free(numbers);

    my_malloc_dump();
    my_malloc_cleanup();

    return 0;
}
```

Compile:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g \
    -Iinclude \
    src/my_malloc.c examples/demo.c \
    -o build/demo
```

## 10. Known Limitations

This is an educational allocator, not a production replacement for the standard C allocator.

Current limitations:

- One fixed 64 KB memory pool.
- No automatic memory pool expansion.
- No thread safety.
- No dedicated free-list organization.
- No production-grade protection against arbitrary invalid pointers or metadata corruption.
- No individual block release to the operating system.
- Linear first-fit search through the block list.

## 11. Future Improvements

Potential extensions include:

- Multiple memory pools.
- Dynamic pool expansion using additional `mmap()` regions.
- Dedicated free-list organization.
- Best-fit and other allocation strategies.
- Stronger allocator integrity checks.
- Thread safety.
- More detailed fragmentation analysis.
- Allocation performance benchmarks.
- Improved allocator statistics.

## 12. Learning Outcomes

This project provided practical experience with:

- C pointers and pointer arithmetic.
- Structures and linked lists.
- Virtual memory and memory mappings.
- Linux system calls.
- Memory alignment and structure padding.
- First-fit allocation.
- Block splitting and coalescing.
- Internal and external fragmentation.
- Integer overflow protection.
- Memory ownership and lifetime.
- Dynamic memory reallocation.
- GCC, GDB, Make and Git.
- AddressSanitizer and UndefinedBehaviorSanitizer.

The primary objective was to understand how memory allocation works internally by implementing an allocator incrementally rather than relying on the standard library implementation.

---

**Project:** `my_malloc` - Educational custom memory allocator in C.

**Development environment:** Fedora Linux, GCC, GNU Make and VS Code.