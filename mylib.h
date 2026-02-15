#ifndef MYLIB_H
#define MYLIB_H

#include <stddef.h> // For size_t

/**
 * @brief Allocates a block of memory of at least 'size' bytes.
 * Uses a First-Fit strategy with block splitting.
 * * @param size The number of bytes to allocate.
 * @return void* Pointer to the allocated memory, or NULL if failed.
 */
void *my_malloc(size_t size);

/**
 * @brief Frees a block of memory previously allocated by my_malloc.
 * Marks the block as available for reuse.
 * If it's the last block in the heap, it returns memory to the OS.
 * * @param ptr Pointer to the memory block to free.
 */
void my_free(void *ptr);

#endif // MYLIB_H