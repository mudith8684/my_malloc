#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include <stddef.h>

void *my_malloc(size_t size);
void my_free(void *ptr);
void my_malloc_dump(void);
void *my_calloc(size_t count, size_t size);
void *my_realloc(void *ptr, size_t new_size);
void my_malloc_cleanup(void);

#endif