#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "mylib.h"

int main()
{
    printf("Initial Break: %p\n", sbrk(0));

    void *a = my_malloc(100);
    printf("A: %p\n", a);

    my_free(a);
    printf("After Free (A): %p\n", sbrk(0));

    void *blocker = my_malloc(10);
    void *split_target = my_malloc(100);
    void *top_guard = my_malloc(10);

    printf("Blocker: %p\n", blocker);
    printf("Split Target: %p\n", split_target);
    printf("Top Guard: %p\n", top_guard);

    my_free(split_target);

    void *small = my_malloc(20);
    printf("Small: %p\n", small);

    if (small == split_target)
    {
        printf("SUCCESS: Split worked!\n");
    }
    else
    {
        printf("FAILURE: Split did not occur.\n");
    }

    exit(EXIT_SUCCESS);
}