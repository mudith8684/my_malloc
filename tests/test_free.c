#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    printf("=== Initial allocations ===\n");

    int *a = my_malloc(sizeof(int));
    int *b = my_malloc(sizeof(int));
    int *c = my_malloc(sizeof(int));

    if (a == NULL || b == NULL || c == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    *a = 42;
    *b = 99;
    *c = 123;

    printf("A: %d at %p\n", *a, (void *)a);
    printf("B: %d at %p\n", *b, (void *)b);
    printf("C: %d at %p\n", *c, (void *)c);

    printf("\n=== Freeing B ===\n");

    my_free(b);

    printf("B has been freed.\n");

    printf("\n=== Reallocating ===\n");

    int *d = my_malloc(sizeof(int));

    if (d == NULL) {
        printf("Reallocation failed\n");
        return 1;
    }

    *d = 777;

    printf("D: %d at %p\n", *d, (void *)d);

    printf("\n=== Verification ===\n");

    printf("A: %d\n", *a);
    printf("C: %d\n", *c);
    printf("D: %d\n", *d);

    printf("B and D share the same address: %s\n", b == d ? "YES" : "NO");

    return 0;
}