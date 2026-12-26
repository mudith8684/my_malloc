#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    int *a = my_malloc(100);
    int *b = my_malloc(200);
    int *c = my_malloc(300);

    if (a == NULL || b == NULL || c == NULL) {
        printf("Initial allocation failed\n");
        return 1;
    }

    printf("A: %p\n", (void *)a);
    printf("B: %p\n", (void *)b);
    printf("C: %p\n", (void *)c);

    printf("\nFreeing A and C first...\n");

    my_free(a);
    my_free(c);

    printf("Freeing B last...\n");

    my_free(b);

    printf("\nRequesting 400 bytes...\n");

    void *d = my_malloc(400);

    if (d == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    printf("D: %p\n", d);
    printf("Entire region successfully coalesced: %s\n", d == a ? "YES" : "NO");

    return 0;
}