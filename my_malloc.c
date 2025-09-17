#include "memory.h"
#include "rb_tree.h"

t_rb_node* g_free_blocks_root = NULL;
t_block* g_heap_start = NULL;
pthread_mutex_t g_malloc_mutex = PTHREAD_MUTEX_INITIALIZER;

// New memory request
static t_block* request_space(size_t size) {
    size_t total_size = ALIGN(size + sizeof(t_block));
    if (total_size < (size_t)(4 * PAGE_SIZE)) {
        total_size = (size_t)(4 * PAGE_SIZE);
    }

    t_block* block = mmap(NULL, total_size, PROT_READ | PROT_WRITE,
                           MAP_PRIVATE | MAP_ANON, -1, 0);
    if (block == MAP_FAILED) {
        return NULL;
    }

    block->size = total_size - sizeof(t_block);
    block->is_free = 1;
    block->next = NULL;
    block->prev = NULL;

    // Add new block to tree
    t_rb_node* node = (t_rb_node*)((void*)block + sizeof(t_block));
    node->key_size = block->size;
    rb_insert(&g_free_blocks_root, node);

    return block;
}

// Spliting block to two parts - one for user, second for free
static void split_block(t_block* block, size_t new_size) {
    size_t remaining_size = block->size - new_size - sizeof(t_block);

    t_block* new_free_block = (t_block*)((void*)block + sizeof(t_block) + new_size);
    new_free_block->size = remaining_size;
    new_free_block->is_free = 1;
    new_free_block->next = block->next;
    new_free_block->prev = block;
    if (block->next) {
        block->next->prev = new_free_block;
    }
    
    block->size = new_size;
    block->next = new_free_block;

    // Add new block to tree
    t_rb_node* node = (t_rb_node*)((void*)new_free_block + sizeof(t_block));
    node->key_size = new_free_block->size;
    rb_insert(&g_free_blocks_root, node);
}

void* my_malloc(size_t size){
    if (size == 0) size = 1;
    size = ALIGN(size);

    pthread_mutex_lock(&g_malloc_mutex);

    size_t required_size = ALIGN(size);
    
    // Find block
    t_rb_node* found_node = rb_search(g_free_blocks_root, required_size);
    t_block* block_to_alloc = NULL;

    if (found_node != NULL) {
        block_to_alloc = (t_block*)((void*)found_node - sizeof(t_block));
        rb_delete(&g_free_blocks_root, found_node);

        if (block_to_alloc->size >= required_size + sizeof(t_block) + MIN_BLOCK_SIZE) {
            split_block(block_to_alloc, required_size);
        }
    } else {
        t_block* new_arena = request_space(required_size);
        if (!new_arena) {
            pthread_mutex_unlock(&g_malloc_mutex);
            return NULL;
        }

        if (g_heap_start == NULL) {
            g_heap_start = new_arena;
        } else {
            t_block* last = g_heap_start;
            while(last->next) last = last->next;
            last->next = new_arena;
            new_arena->prev = last;
        }

        found_node = rb_search(g_free_blocks_root, required_size);
        block_to_alloc = (t_block*)((void*)found_node - sizeof(t_block));
        rb_delete(&g_free_blocks_root, found_node);

        if (block_to_alloc->size >= required_size + sizeof(t_block) + MIN_BLOCK_SIZE) {
            split_block(block_to_alloc, required_size);
        }
    }

    block_to_alloc->is_free = 0;
    pthread_mutex_unlock(&g_malloc_mutex);

    return (void*)block_to_alloc + sizeof(t_block);
}