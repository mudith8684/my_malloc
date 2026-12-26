#include <stdio.h>
#include <sys/mman.h>

int main(void) {
    size_t size = 4096;

    /*
    void *mmap(
        void *addr,     // Preferred starting address
        size_t length,  // Number of bytes requested
        int prot,       // Memory permissions
        int flags,      // Types of mappings
        int fd,         // File descriptor, if file-backed
        off_t offset    // Offset into the file
    );
    */

    void *memory = mmap(
        NULL,
        size,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if (memory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    printf("Memory successfully allocated!\n");
    printf("Address: %p\n", memory);

    int *number = (int *)memory;

    *number = 42;

    printf("Stored value: %d\n", *number);

    if (munmap(memory, size) == -1) {
        perror("munmap");
        return 1;
    }

    printf("Memory successfully released!\n");

    return 0;
}