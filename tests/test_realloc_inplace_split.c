#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    int *a = my_malloc(2 * sizeof(int));
    int *b = my_malloc(1000);
    int *c = my_malloc(100);

    if (a == NULL || b == NULL || c == NULL) {
        printf("Initial allocation failed\n");
        return 1;
    }

    a[0] = 42;
    a[1] = 99;

    void *original = a;

    printf("Original A: %p\n", original);

    // Free the block directly after A.
    my_free(b);

    // Grow A into B, leaving enough space for a new block.
    int *resized = my_realloc(a, 200);

    if (resized == NULL) {
        printf("Reallocation failed\n");
        return 1;
    }

    printf("Resized A: %p\n", (void *)resized);

    printf("Same address: %s\n", resized == original ? "YES" : "NO");

    printf("Preserved data: %d %d\n", resized[0], resized[1]);

    printf("\nAllocator state after resizing:\n");
    my_malloc_dump();

    my_free(resized);
    my_free(c);

    printf("\nFinal allocator state:\n");
    my_malloc_dump();

    my_malloc_cleanup();

    return 0;
}