#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void) {
    long page_size = sysconf(_SC_PAGESIZE);

    if (page_size == -1) {
        perror("sysconf");
        return 1;
    }

    printf("System page size: %ld bytes\n", page_size);

    size_t size = (size_t) page_size * 4;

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

    printf("Mapped address: %p\n", memory);
    printf("Mapped size: %zu bytes\n", size);

    unsigned char *p = (unsigned char *) memory;
    for(size_t i = 0; i < 4; i++) {
        size_t offset = i * (size_t) page_size;
        p[offset] = (unsigned char) (i + 1);
        printf("Wrote %u to offset %zu (address %p).\n", p[offset], offset, (void *)(p + offset));
    }

    if(munmap(memory, size) == -1) {
        perror("munmap");
        return 1;
    }

    return 0;
}