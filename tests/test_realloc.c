#include <stdio.h>
#include <string.h>
#include "my_malloc.h"

int main(void) {
    printf("=== Test 1: Growing allocation ===\n");

    int *numbers = my_malloc(5 * sizeof(int));

    if (numbers == NULL) {
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        numbers[i] = (i + 1) * 10;
    }

    int *larger = my_realloc(numbers, 20 * sizeof(int));

    if (larger == NULL) {
        my_free(numbers);
        return 1;
    }

    numbers = larger;

    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    printf("\n=== Test 2: Shrinking allocation ===\n");

    int *smaller = my_realloc(numbers, 2 * sizeof(int));

    if (smaller == NULL) {
        my_free(numbers);
        return 1;
    }

    numbers = smaller;

    printf("First value: %d\n", numbers[0]);
    printf("Second value: %d\n", numbers[1]);

    printf("\n=== Test 3: NULL pointer ===\n");

    void *new_ptr = my_realloc(NULL, 100);

    printf("Allocation: %s\n",
           new_ptr != NULL ? "SUCCESS" : "FAILED");

    printf("\n=== Test 4: Zero-size request ===\n");

    void *zero_ptr = my_realloc(numbers, 0);

    printf("Returned NULL: %s\n",
           zero_ptr == NULL ? "YES" : "NO");

    my_free(new_ptr);

    return 0;
}