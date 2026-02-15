# Custom Memory Allocator (malloc/free) Implementation

A production-grade implementation of a dynamic memory allocator written in C. This project builds a custom version of `malloc()` and `free()` from scratch using the `sbrk` system call, demonstrating core Systems Programming concepts such as heap management, pointer arithmetic, and metadata embedding.

## Project Architecture

This allocator replaces the standard C library's memory management with a manual implementation to demonstrate how the Operating System manages the Heap segment of a process.

### Core Algorithms

1.  **First-Fit Allocation Strategy:**
    * Traverses the linked list of free blocks and selects the first block that satisfies the requested size.
    * Ensures efficient scanning time ($O(N)$) for simple workloads.

2.  **Block Splitting (Fragmentation Control):**
    * When a chosen free block is significantly larger than the requested size, it is split into two: one allocated block returned to the user, and a new smaller free block remaining in the list.
    * This minimizes internal fragmentation.

3.  **Heap Trimming:**
    * When `free()` is called on the topmost block in the heap (adjacent to the program break), the allocator invokes `sbrk` with a negative value to return that physical memory to the Operating System.

4.  **Embedded Metadata:**
    * Utilizes a hidden `struct list_node` header stored immediately before the user pointer to track block size and status (`is_free`).

## File Structure

* **mylib.h**: Public interface definitions for the allocator API.
* **mylib.c**: Implementation logic for memory management, linked list traversal, and `sbrk` interaction.
* **main.c**: Test driver to verify allocation distances, pointer arithmetic correctness, and memory reuse.

## Build and Usage

This project is designed to be compiled manually using the GCC toolchain on a Linux environment (Native or WSL2).

### Prerequisites

* GCC Compiler
* Linux Environment (required for `sbrk` and `unistd.h`)

### Compilation

Compile the library and the test driver together. The `-O2` flag is recommended for standard system optimization levels.

`gcc -Wall -Wextra -O2 mylib.c main.c -o memtest`

### Execution
Run the test binary:
`./memtest`

### Verification Criteria

The test driver validates the allocator by performing the following checks:

<b>Metadata Overhead</b>: Verifies that sequential allocations are separated by exactly size + overhead bytes (typically 34 bytes for a 10-byte allocation on 64-bit systems).

<b>Memory Reuse</b>: Verifies that freeing a block and immediately requesting the same size returns the exact same memory address (proving the linked list logic works).

<b>Heap Contraction</b>: Verifies that the Program Break address decreases when the top block is freed.

### Technical Implementation Details
<b>Alignment</b>: Metadata structures are naturally aligned to machine word boundaries.

<b>System Calls</b>: Directly invokes sbrk() to manipulate the data segment.

<b>Safety</b>: Checks for (void*)-1 on system call failures to prevent heap corruption.