/*
#include <stdio.h>
#include <stdint.h>
#include "my_malloc.h"

int main(void) {
    printf("Testing my_malloc()\n\n");

    int *a = my_malloc(sizeof(int));

    if (a == NULL) {
        printf("Allocation A failed\n");
        return 1;
    }

    *a = 42;

    printf("A address: %p\n", (void *)a);
    printf("A value: %d\n", *a);

    // Second allocation should fail in this version.
    int *b = my_malloc(sizeof(int));

    if (b == NULL) {
        printf("Allocation B failed (expected)\n");
    } else {
        *b = 99;
        printf("B value: %d\n", *b);
    }

    // Verify alignment.
    printf("\nAlignment check: %lu\n", (unsigned long)((uintptr_t)a % _Alignof(max_align_t)));

    return 0;
}
*/

#include <stdio.h>
#include "my_malloc.h"

int main(void) {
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

    return 0;
}