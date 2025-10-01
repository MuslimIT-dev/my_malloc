#include "memory.h"
#include "rb_tree.h"

void my_free(void* ptr){
    if (!ptr) {
        return;
    }
    
    pthread_mutex_lock(&g_malloc_mutex);

    t_block* block_to_free = (t_block*)(ptr - sizeof(t_block));
    block_to_free->is_free = 1;

    if (block_to_free->prev && block_to_free->prev->is_free) {
        t_block* prev_block = block_to_free->prev;
        // Delete prev_block from tree
        rb_delete(&g_free_blocks_root, (t_rb_node*)((void*)prev_block + sizeof(t_block)));
        
        prev_block->size += sizeof(t_block) + block_to_free->size;
        prev_block->next = block_to_free->next;
        if (block_to_free->next) {
            block_to_free->next->prev = prev_block;
        }
        block_to_free = prev_block;
    }

    if (block_to_free->next && block_to_free->next->is_free) {
        t_block* next_block = block_to_free->next;
        // Delete next_block
        rb_delete(&g_free_blocks_root, (t_rb_node*)((void*)next_block + sizeof(t_block)));

        block_to_free->size += sizeof(t_block) + next_block->size;
        block_to_free->next = next_block->next;
        if (next_block->next) {
            next_block->next->prev = block_to_free;
        }
    }

    t_rb_node* node = (t_rb_node*)(ptr);
    node->key_size = block_to_free->size;
    rb_insert(&g_free_blocks_root, node);

    pthread_mutex_unlock(&g_malloc_mutex);
}