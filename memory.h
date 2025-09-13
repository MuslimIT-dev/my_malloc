#ifndef MEMORY_H
#define MEMORY_H

#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h>

// main functions
void* my_malloc(size_t size);
void* calloc(size_t num, size_t size);
void* realloc(void* ptr, size_t new_size);
void my_free(void *ptr);

#endif