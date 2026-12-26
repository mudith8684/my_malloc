#include <stdio.h>
#include <stdint.h>
#include "my_malloc.h"

int main(void) {
    printf("=== Test 1: Shrink in place ===\n");

    int *a = my_malloc(10 * sizeof(int));

    if (a == NULL) return 1;

    for (int i = 0; i < 10; i++) {
        a[i] = (i + 1) * 10;
    }

    int *smaller = my_realloc(a, 2 * sizeof(int));

    if (smaller == NULL) {
        my_free(a);
        return 1;
    }

    printf("Same address: %s\n", smaller == a ? "YES" : "NO");

    printf("Values: %d %d\n", smaller[0], smaller[1]);

    printf("\n=== Test 2: Grow allocation ===\n");

    int *larger = my_realloc(smaller, 100 * sizeof(int));

    if (larger == NULL) {
        my_free(smaller);
        return 1;
    }

    printf("Preserved values: %d %d\n", larger[0], larger[1]);

    printf("\n=== Test 3: Overflow ===\n");

    void *overflow = my_realloc(larger, SIZE_MAX);

    printf("Overflow rejected: %s\n", overflow == NULL ? "YES" : "NO");

    // Original allocation should still be valid.
    printf("Original data preserved: %d %d\n", larger[0], larger[1]);

    my_free(larger);

    return 0;
}