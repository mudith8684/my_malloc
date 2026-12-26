#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>

struct block {
    size_t size;
    int free;
    struct block *next;
};

size_t align_up(size_t size, size_t alignment) {
    if(alignment == 0) {
        return size;
    }
    
    size_t remainder = size % alignment;
    
    if(remainder == 0) {
        return size;
    }
    
    return size + (alignment - remainder);
}

int main(void) {
    size_t pool_size = 64 * 1024;

    size_t alignment = _Alignof(max_align_t);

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

    size_t aligned_meta = align_up(sizeof(struct block), alignment);

    void *user_mem = (void *)((char *)memory + aligned_meta);

    first->size = pool_size - aligned_meta;
    first->free = 1;
    first->next = NULL;

    printf("sizeof(struct block): %zu\n", sizeof(struct block));
    printf("alignment: %zu\n", alignment);
    printf("aligned metadata size: %zu\n", aligned_meta);
    printf("user memory address: %p\n", user_mem);

    uintptr_t addr = (uintptr_t) user_mem;
    printf("alignment check: %zu\n", addr % alignment);

    if(munmap(memory, pool_size) == -1) {
        perror("munmap");
        return 1;
    }

    printf("Pool released.\n");
    return 0;
}