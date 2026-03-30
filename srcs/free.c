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

    block->is_used = false;
}


static  void    remove_segment_on_last_block(t_block *block) {
    t_segment   *segment = block->segment_link;
    t_block     *current_block = segment->blocks;
    size_t      i = 0;

    while (current_block) {
        i++;
        current_block = current_block->next;
    }

    if (i != 1) return;

    if (segment->next)
        segment->next->prev = segment->prev;
    if (segment->prev)
        segment->prev->next = segment->next;
    if (!segment->prev && !segment->next)
        get_zone()->tiny = NULL;

    printf("Segment removed! %zu\n", segment->size);
    munmap(segment, segment->size);
}
void    free(void *ptr) {
    if (!ptr) return;

    t_block *block = ((t_block *)ptr - 1);

    if (!IS_LARGE(block->size)) {
        merge_block(block);
        remove_segment_on_last_block(block);
        return;
    }

    remove_large_segment(block);
}
