#include <unistd.h>
#include <stdio.h>

int main(void)
{
    void *memory = sbrk(4096);

    if (memory == (void *) -1)
    {
        perror("sbrk");
        return 1;
    }

    printf("Allocated address: %p\n", memory);

    return 0;
}