#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>

struct block {
    size_t size;
    int free;
    struct block *next;
};

int main(void) {
    size_t pool_size = 64 * 1024;
    size_t alignment = _Alignof(max_align_t);
    size_t header_size = (sizeof(struct block) + alignment - 1) / alignment * alignment;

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
    first->size = pool_size - header_size;
    first->free = 1;
    first->next = NULL;
    size_t requested = 100;

    size_t aligned_requested = (requested + alignment - 1) / alignment * alignment;
    struct block *second = (struct block *)((char *)first + header_size + aligned_requested);
    second->size = first->size - aligned_requested - header_size;
    second->free = 1;
    second->next = first->next;

    first->size = aligned_requested;
    first->free = 0;
    first->next = second;

    printf("first  block: size=%zu  free=%d  next=%p\n", first->size, first->free, (void *)first->next);
    printf("second block: size=%zu  free=%d  next=%p\n", second->size, second->free, (void *)second->next);

    printf("\nAlignment checks:\n");
    printf("First block: %zu\n", (size_t)((uintptr_t)first % alignment));
    printf("Second block: %zu\n", (size_t)((uintptr_t)second % alignment));

    if(munmap(memory, pool_size) == -1) {
        perror("munmap");
        return 1;
    }

    return 0;
}