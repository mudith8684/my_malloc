#include <stdio.h>
#include <sys/mman.h>

int main(void) {
    size_t size = 64 * 1024; // 65,536 bytes for memory pool

    void *memory = mmap(
        NULL,
        size,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if(memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    printf("Pool address: %p\n", memory);
    printf("Pool size: %zu bytes\n", size);

    unsigned char *pool = (unsigned char *) memory;
    pool[0] = 42;
    pool[size - 1] = 99;

    printf("First byte: %u\n", (unsigned)pool[0]);
    printf("Last byte: %u\n", (unsigned)pool[size - 1]);

    if(munmap(memory, size) == -1) {
        perror("munmap");
        return 1;
    }

    return 0;
}