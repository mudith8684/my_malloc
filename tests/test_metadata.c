#include <stdio.h>
#include <stddef.h>

struct block {
    size_t size;
    int free;
    struct block *next;
};

int main(void) {
    struct block a, b;
    a.size = 100;
    a.free = 0;
    b.size = 200;
    b.free = 1;
    a.next = &b;
    b.next = NULL;
    printf("Block a: size=%zu, free=%d\n", a.size, a.free);
    printf("Block b: size=%zu, free=%d\n", b.size, b.free);
    printf("\nTraversal:\n");
    for(struct block *current = &a; current != NULL; current = current->next) {
        printf("  block size: %zu\n", current->size);
    }
    return 0;
}