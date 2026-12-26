#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    printf("=== Allocating four large blocks ===\n");

    void *a = my_malloc(16000);
    void *b = my_malloc(16000);
    void *c = my_malloc(16000);
    void *d = my_malloc(16000);

    if (a == NULL || b == NULL || c == NULL || d == NULL) {
        printf("Initial allocations failed\n");
        return 1;
    }

    my_malloc_dump();

    printf("\n=== Freeing A and C ===\n");

    my_free(a);
    my_free(c);

    my_malloc_dump();

    printf("\n=== Requesting 20000 bytes ===\n");

    void *e = my_malloc(20000);

    if (e == NULL) {
        printf("Allocation failed due to fragmentation: YES\n");
    } else {
        printf("Unexpected success: %p\n", e);
        my_free(e);
    }

    printf("\n=== Freeing B ===\n");

    my_free(b);

    my_malloc_dump();

    printf("\n=== Retrying 20000-byte allocation ===\n");

    e = my_malloc(20000);

    printf("Allocation after coalescing: %s\n", e != NULL ? "SUCCESS" : "FAILED");

    if (e != NULL) {
        printf("Reused merged region: %s\n", e == a ? "YES" : "NO");
        my_free(e);
    }

    my_free(d);

    my_malloc_dump();

    return 0;
}