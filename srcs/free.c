#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"
// The free() function deallocates the memory allocation pointed to by ptr. If ptr
// is a NULL pointer, no operation is performed.

// If there is an error, the malloc() and realloc() functions return a NULL pointer.


t_zone      *get_zone(void);


static    void    merge_block(t_block *block) {
    if (!block)
        return;

    if (block->next && !block->next->is_used) {
        block->size += (sizeof(t_block) + block->next->size);
        block->next = block->next->next;
        if (block->next)
            block->next->prev = block;
    }

    if (block->prev && !block->prev->is_used) {
        block->prev->size += (sizeof(t_block) + block->size);
        block->prev->next = block->next;
        if (block->next)
            block->next->prev = block->prev;
    }
}

#include <stdio.h>
void    free(void *ptr) {
    if (!ptr) return;

    t_block *block = ((t_block *)ptr - 1);

    if (!IS_LARGE(block->size)) {

        merge_block(block);

        block->is_used = false;

        return;
    }

    (void)ptr;
}
