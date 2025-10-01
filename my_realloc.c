#include "memory.h"

void* my_realloc(void* ptr, size_t new_size) {
    if (!ptr) {
        return my_malloc(new_size);
    }
    if (new_size == 0) {
        my_free(ptr);
        return NULL;
    }

    t_block* block = (t_block*)(ptr - sizeof(t_block));
    size_t aligned_new_size = ALIGN(new_size);

    if (block->size >= aligned_new_size) {
        return ptr;
    }

    void* new_ptr = my_malloc(aligned_new_size);
    if (!new_ptr) {
        return NULL;
    }

    memcpy(new_ptr, ptr, block->size);
    my_free(ptr);

    return new_ptr;
}