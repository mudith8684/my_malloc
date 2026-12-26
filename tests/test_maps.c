#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void) {
    size_t size = 4096;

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

    printf("Our mapping: %p\n", memory);

    printf("\nPress ENTER to continue...");
    getchar(); // for ENTER

    if(munmap(memory, size) == -1) {
        perror("munmap");
        return 1;
    }

    return 0;
}