#include "memory.h"

void* my_calloc(size_t num, size_t size){
    size_t total_size = num * size;
    if (num != 0 && total_size / num != size) {
        return NULL;
    }

    void* ptr = my_malloc(total_size);
    if (ptr) {
        memset(ptr, 0, total_size);
    }
    return ptr;
}