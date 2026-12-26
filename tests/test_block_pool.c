#include <stdio.h>
#include <stddef.h>
#include <sys/mman.h>

struct block {
    size_t size;
    int free;
    struct block *next;
};

int main(void) {
    size_t pool_size = 64 * 1024;

    void *memory = mmap(
        NULL,
        pool_size,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if(memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    struct block *first = (struct block *) memory;
    first->size = pool_size - sizeof(struct block);
    first->free = 1;
    first->next = NULL;

    printf("Block metadata:\n");
    printf("  address: %p\n", (void *)first);
    printf("  size: %zu\n", first->size);
    printf("  free: %d\n", first->free);
    printf("  next: %p\n", (void *)first->next);

    unsigned char *user_mem = (unsigned char *)first + sizeof(struct block);

    *user_mem = 42;

    printf("User memory first byte: %u\n", (unsigned)*user_mem);

    if(munmap(memory, pool_size) == -1) {
        perror("munmap");
        return 1;
    }

    printf("Pool released.\n");
    return 0;
}