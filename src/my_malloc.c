#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <string.h>

#include "my_malloc.h"

#define POOL_SIZE (64 * 1024)

struct block {
    size_t size;
    int free;
    struct block *next;
    size_t requested_size;
};

static void *memory_pool = NULL;
static struct block *free_list = NULL;

static size_t align_up(size_t size, size_t alignment) {
    if(alignment == 0) {
        return size;
    }

    size_t remainder = size % alignment;

    if(remainder == 0) {
        return size;
    } // @mod(alignment) == 0

    size_t padding = alignment - remainder;

    if(size > SIZE_MAX - padding) {
        return 0;
    } // Overflow check

    return size + padding;
}

static int allocator_init(void) {
    size_t alignment = _Alignof(max_align_t);
    size_t header_size = align_up(sizeof(struct block), alignment);

    if (header_size == 0 || header_size >= POOL_SIZE) {
        return -1;
    }

    memory_pool = mmap(
        NULL,
        POOL_SIZE,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if(memory_pool == MAP_FAILED) {
        memory_pool = NULL;
        perror("mmap");
        return -1;
    }

    free_list = (struct block *)memory_pool;
    free_list->size = POOL_SIZE - header_size;
    free_list->free = 1;
    free_list->next = NULL;
    free_list->requested_size = 0;
    return 0;
}

void *my_malloc(size_t size) {
    if(size == 0) {
        return NULL;
    } // Reject zero-size requests

    size_t alignment = _Alignof(max_align_t);
    size_t header_size = align_up(sizeof(struct block), alignment);
    size_t aligned_size = align_up(size, alignment);

    if (header_size == 0 || aligned_size == 0) {
        return NULL;
    } // Check for alignment overflow

    if(free_list == NULL) {
        if (allocator_init() == -1) {
            return NULL;
        }
    } // Initialize allocator if necessary

    struct block *current = free_list;

    while(current != NULL) {
        if(current->free && current->size >= aligned_size) {
            size_t remaining = current->size - aligned_size;

            if (remaining >= header_size && remaining - header_size >= alignment) {
                struct block *new_block = (struct block *)(
                    (char *)current + header_size + aligned_size
                );
                new_block->size = remaining - header_size;
                new_block->free = 1;
                new_block->next = current->next;
                new_block->requested_size = 0;

                current->size = aligned_size;
                current->next = new_block;
            } // Split only if another header and useful payload can fit

            current->free = 0; // Mark selected block as allocated
            current->requested_size = size;

            return (void *)((char *)current + header_size); // Return pointer to user memory
        }
        current = current->next;
    } // Traverse, align with padding for metadata

    return NULL;
}

void my_malloc_dump(void) {
    struct block *current = free_list;
    size_t total_free = 0;
    size_t total_allocated = 0;
    size_t block_count = 0;

    printf("\n========== Allocator State ==========\n");
    while (current != NULL) {
        printf("Block %zu\n", block_count);
        printf("  Address: %p\n", (void *)current);
        printf("  Size:    %zu bytes\n", current->size);
        printf("  Status:  %s\n", current->free ? "FREE" : "ALLOCATED");
        printf("  Next:    %p\n", (void *)current->next);
        if (current->free) {
            total_free += current->size;
        } else {
            total_allocated += current->size;
        }

        block_count++;
        current = current->next;
    }

    printf("\nTotal blocks: %zu\n", block_count);
    printf("Free payload: %zu bytes\n", total_free);
    printf("Allocated payload: %zu bytes\n", total_allocated);
    printf("=====================================\n");
}

void *my_calloc(size_t count, size_t size) {
    if(count == 0 || size == 0) {
        return NULL;
    }
    if(count > SIZE_MAX / size) {
        return NULL;
    }
    size_t total = count * size;
    void *ptr = my_malloc(total);
    if(ptr == NULL) {
        return NULL;
    }
    memset(ptr, 0, total);
    return ptr;
}

void *my_realloc(void *ptr, size_t new_size) {
    if (ptr == NULL) {
        return my_malloc(new_size);
    } // NULL behaves like malloc

    if (new_size == 0) {
        my_free(ptr);
        return NULL;
    } // Chosen zero-size policy

    size_t alignment = _Alignof(max_align_t);
    size_t aligned_size = align_up(new_size, alignment);

    if (aligned_size == 0) {
        return NULL;
    }

    // Find the existing allocation
    struct block *current = free_list;
    struct block *target = NULL;

    size_t header_size = align_up(sizeof(struct block), alignment);

    if (header_size == 0 || aligned_size == 0) {
        return NULL;
    }

    while (current != NULL) {
        void *payload = (char *)current + header_size;
        if (payload == ptr) {
            target = current;
            break;
        }
        current = current->next;
    }

    if (target == NULL || target->free) {
        return NULL;
    } // Invalid or already freed allocation

    if (target->size >= aligned_size) {
        target->requested_size = new_size;
        return ptr;
    } // Existing capacity is sufficient

    if (target->next != NULL && target->next->free) {
        struct block *next = target->next;
        size_t combined_size = target->size + header_size + next->size;

        if (combined_size >= aligned_size) {
            // Absorb the next block
            target->size = combined_size;
            target->next = next->next;

            // Calculate remaining space
            size_t remaining = combined_size - aligned_size;

            // Split the remaining space if useful
            if (remaining >= header_size && remaining - header_size >= alignment) {
                struct block *new_block = (struct block *)(
                    (char *)target + header_size + aligned_size
                );
                new_block->size = remaining - header_size;
                new_block->free = 1;
                new_block->next = target->next;
                new_block->requested_size = 0;

                target->size = aligned_size;
                target->next = new_block;
            }

            target->requested_size = new_size;

            // Original address is preserved
            return ptr;
        }
    } // Try growing into the next adjacent free block

    void *new_ptr = my_malloc(new_size); // Allocate a new block

    if (new_ptr == NULL) {
        return NULL;
    } // Original allocation remains untouched

    size_t copy_size = target->requested_size < new_size ? target->requested_size : new_size; // Preserve the original requested data
    memcpy(new_ptr, ptr, copy_size);
    my_free(ptr); // Release old allocation only after copying
    return new_ptr;
}

static void coalesce(void) {
    size_t alignment = _Alignof(max_align_t);
    size_t header_size = align_up(sizeof(struct block), alignment);
    struct block *current = free_list;

    while (current != NULL && current->next != NULL) {
        struct block *next = current->next;
        if (current->free && next->free) {
            current->size += header_size + next->size; // Merge the next block into the current block
            current->next = next->next; // Remove the next block from the linked list
            // Don't advance yet, there might be another free block immediately after
        } else {
            current = current->next;
        }
    }
}

void my_free(void *ptr) {
    if(ptr == NULL) {
        return;
    }

    size_t alignment = _Alignof(max_align_t);
    size_t header_size = align_up(sizeof(struct block), alignment);

    struct block *current = free_list;

    while(current != NULL) {
        void *payload = (char *)current + header_size;
        if(payload == ptr) {
            if(current->free) {
                return;
            }
            current->free = 1;
            current->requested_size = 0;
            coalesce();
            return;
        }
        current = current->next;
    }
}

void my_malloc_cleanup(void) {
    if (memory_pool == NULL) {
        return;
    }

    if (munmap(memory_pool, POOL_SIZE) == -1) {
        perror("munmap");
        return;
    }

    memory_pool = NULL;
    free_list = NULL;
}