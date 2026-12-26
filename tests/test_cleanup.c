#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    int *a = my_malloc(sizeof(int));

    if (a == NULL) {
        return 1;
    }

    *a = 42;

    printf("Before cleanup: %d\n", *a);

    my_free(a);

    my_malloc_cleanup();

    printf("Allocator cleaned up.\n");

    // Test that the allocator can initialize again.
    int *b = my_malloc(sizeof(int));

    if (b == NULL) {
        printf("Reinitialization failed\n");
        return 1;
    }

    *b = 99;

    printf("After reinitialization: %d\n", *b);

    my_free(b);
    my_malloc_cleanup();

    return 0;
}