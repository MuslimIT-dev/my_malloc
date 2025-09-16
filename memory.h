#ifndef MEMORY_H
#define MEMORY_H

#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h>
#include <string.h>
#include <pthread.h>

#define PAGE_SIZE getpagesize()
#define MIN_BLOCK_SIZE (sizeof(t_rb_node))
#define ALIGNMENT 8
#define ALIGN(size) (((size) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

// struct of title which stands before blocks of memory
typedef struct s_block {
    size_t size; // user data size
    int is_free; // Flag: 1 if block is free, 0 if block is not free
    struct s_block* next; // Next block
    struct s_block* prev; // Previous block
} t_block;

// red & black tree struct
typedef enum { RED, BLACK } e_color;

typedef struct s_rb_node {
    e_color color;
    size_t key_size; // Block size - key for tree
    struct s_rb_node* parent;
    struct s_rb_node* left;
    struct s_rb_node* right;
} t_rb_node;

// Global "data base"
static t_rb_node* g_free_blocks_root = NULL;
static t_block* g_heap_start = NULL;
static pthread_mutex_t g_malloc_mutex = PTHREAD_MUTEX_INITIALIZER;

// main functions
void* my_malloc(size_t size);
void* calloc(size_t num, size_t size);
void* realloc(void* ptr, size_t new_size);
void my_free(void *ptr);

#endif