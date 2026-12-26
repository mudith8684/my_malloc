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