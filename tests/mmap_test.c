#include <sys/mman.h>
#include <stdio.h>

int main(void) {
    size_t size = 4096;
    void *ptr = mmap(
        NULL,
        size,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );
    if(ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    printf("Memory address: %p\n", ptr);
    munmap(ptr, size);
    return 0;
}