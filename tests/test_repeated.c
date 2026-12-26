#include <stdio.h>
#include "my_malloc.h"

#define COUNT 10

int main(void) {
    int *ptrs[COUNT];

    printf("=== Allocating 10 blocks ===\n");

    for (int i = 0; i < COUNT; i++) {
        ptrs[i] = my_malloc(sizeof(int));

        if (ptrs[i] == NULL) {
            printf("Allocation failed at %d\n", i);
            return 1;
        }

        *ptrs[i] = (i + 1) * 10;

        printf("Block %d: %p = %d\n", i, (void *)ptrs[i], *ptrs[i]);
    }

    printf("\n=== Freeing even-indexed blocks ===\n");

    for (int i = 0; i < COUNT; i += 2) {
        my_free(ptrs[i]);
        ptrs[i] = NULL;
    }

    my_malloc_dump();

    printf("\n=== Reallocating freed slots ===\n");

    for (int i = 0; i < COUNT; i += 2) {
        ptrs[i] = my_malloc(sizeof(int));

        if (ptrs[i] == NULL) {
            printf("Reallocation failed at %d\n", i);
            return 1;
        }

        *ptrs[i] = 999;

        printf("New block %d: %p = %d\n", i, (void *)ptrs[i], *ptrs[i]);
    }

    printf("\n=== Freeing everything ===\n");

    for (int i = 0; i < COUNT; i++) {
        my_free(ptrs[i]);
    }

    my_malloc_dump();

    return 0;
}