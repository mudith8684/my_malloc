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

    printf("Initial allocator state:\n");
    my_malloc_dump();

    printf("\nFreeing A and C...\n");

    my_free(a);
    my_free(c);

    my_malloc_dump();

    printf("\nFreeing B...\n");

    my_free(b);

    my_malloc_dump();

    return 0;
}