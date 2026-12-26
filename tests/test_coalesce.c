#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    int *a = my_malloc(100);
    int *b = my_malloc(200);
    int *c = my_malloc(300);

    if (a == NULL || b == NULL || c == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    printf("A: %p\n", (void *)a);
    printf("B: %p\n", (void *)b);
    printf("C: %p\n", (void *)c);

    printf("\nFreeing A and B...\n");

    my_free(a);
    my_free(b);

    // Request more than A or B could individually provide.
    // It should fit in the merged A+B block.
    void *d = my_malloc(280);

    if (d == NULL) {
        printf("Allocation D failed\n");
        return 1;
    }

    printf("D: %p\n", d);
    printf("D reuses the merged region: %s\n", d == a ? "YES" : "NO");

    return 0;
}