/*
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

struct block {
    size_t size;
    int free;
    struct block *next;
};

int main(void) {
    printf("Type alignment requirements:\n");

    printf("char:        %zu\n", _Alignof(char));
    printf("int:         %zu\n", _Alignof(int));
    printf("double:      %zu\n", _Alignof(double));
    printf("long:        %zu\n", _Alignof(long));
    printf("void pointer: %zu\n", _Alignof(void *));
    printf("max_align_t: %zu\n", _Alignof(max_align_t));

    printf("\nStructure alignment:\n");

    printf("struct block: %zu\n", _Alignof(struct block));

    printf("\nStructure size:\n");

    printf("struct block: %zu\n", sizeof(struct block));

    return 0;
}
*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "my_malloc.h"

#define CHECK_ALIGNMENT(ptr, type) \
    printf("%-12s Address: %p | Alignment: %zu | Result: %s\n", \
        #type, (void *)ptr, \
        (size_t)((uintptr_t)ptr % _Alignof(type)), \
        ((uintptr_t)ptr % _Alignof(type)) == 0 ? "PASS" : "FAIL")

int main(void) {
    char *a = my_malloc(sizeof(char));
    int *b = my_malloc(sizeof(int));
    double *c = my_malloc(sizeof(double));
    long *d = my_malloc(sizeof(long));
    long double *e = my_malloc(sizeof(long double));

    if (a == NULL || b == NULL || c == NULL || d == NULL || e == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    CHECK_ALIGNMENT(a, char);
    CHECK_ALIGNMENT(b, int);
    CHECK_ALIGNMENT(c, double);
    CHECK_ALIGNMENT(d, long);
    CHECK_ALIGNMENT(e, long double);

    my_free(a);
    my_free(b);
    my_free(c);
    my_free(d);
    my_free(e);

    return 0;
}