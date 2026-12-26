#include <stdio.h>
#include "my_malloc.h"

int main(void) {
    printf("===== my_malloc Demo =====\n\n");

    // 1. Allocate zero-initialized memory.
    printf("1. Testing my_calloc()\n");

    int *numbers = my_calloc(5, sizeof(int));

    if (numbers == NULL) {
        fprintf(stderr, "calloc failed\n");
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        numbers[i] = (i + 1) * 10;
    }

    printf("Values: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");

    // 2. Resize the allocation.
    printf("2. Testing my_realloc()\n");

    int *resized = my_realloc(numbers, 10 * sizeof(int));

    if (resized == NULL) {
        fprintf(stderr, "realloc failed\n");
        my_free(numbers);
        my_malloc_cleanup();
        return 1;
    }

    numbers = resized;

    printf("Preserved values: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");

    // 3. Allocate another block.
    printf("3. Testing my_malloc()\n");

    int *extra = my_malloc(sizeof(int));

    if (extra == NULL) {
        fprintf(stderr, "malloc failed\n");
        my_free(numbers);
        my_malloc_cleanup();
        return 1;
    }

    *extra = 999;

    printf("Extra allocation: %d\n\n", *extra);

    // 4. Inspect allocator state.
    printf("4. Testing my_malloc_dump()\n");
    my_malloc_dump();

    // 5. Release allocations.
    printf("\n5. Testing my_free()\n");

    my_free(numbers);
    my_free(extra);

    printf("Allocations released.\n");

    my_malloc_dump();

    // 6. Release the entire memory pool.
    my_malloc_cleanup();

    printf("\nAllocator cleanup complete.\n");

    return 0;
}