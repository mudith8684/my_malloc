#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    int *a = my_malloc(2 * sizeof(int));
    int *b = my_malloc(4 * sizeof(int));

    if (a == NULL || b == NULL) {
        printf("Initial allocation failed\n");
        return 1;
    }

    a[0] = 42;
    a[1] = 99;

    printf("Original A: %p\n", (void *)a);
    printf("Original B: %p\n", (void *)b);

    // Free the block immediately following A.
    my_free(b);

    // Request more space for A.
    int *resized = my_realloc(a, 10 * sizeof(int));

    if (resized == NULL) {
        printf("Reallocation failed\n");
        my_free(a);
        return 1;
    }

    printf("Resized A: %p\n", (void *)resized);

    printf("Same address: %s\n", resized == a ? "YES" : "NO");

    printf("Preserved values: %d %d\n", resized[0], resized[1]);

    my_free(resized);

    return 0;
}