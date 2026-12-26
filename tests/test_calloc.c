#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "my_malloc.h"

int main(void) {
    size_t count = 5;
    int *arr = my_calloc(count, sizeof(int));
    if(arr == NULL) {
        fprintf(stderr, "my_calloc failed.\n");
        return 1;
    }
    printf("After calloc:\n");
    for(size_t i = 0; i < count; i++) {
        printf("    arr[%zu] = %d\n", i, arr[i]);
    }
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    arr[3] = 40;
    arr[4] = 50;
    printf("After assignment:\n");
    for (size_t i = 0; i < count; i++) {
        printf("    arr[%zu] = %d\n", i, arr[i]);
    }
    my_free(arr);
    
    if (my_calloc(SIZE_MAX, 2) != NULL) {
        printf("Overflow test: FAILED\n");
    } else {
        printf("Overflow test: PASS\n");
    }

    return 0;
}