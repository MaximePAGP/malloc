#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <sys/mman.h>
#include <stdio.h>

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
        // block = block->prev;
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

    if (segment->type == 0) {
        if (!segment->prev && segment->next)
            get_zone()->tiny = segment->next;
        if (!segment->prev && !segment->next)
            get_zone()->tiny = NULL;
    } else if (segment->type == 1) {
        if (!segment->prev && segment->next)
            get_zone()->small = segment->next;
        if (!segment->prev && !segment->next)
            get_zone()->small = NULL;
    }

    printf("Segment removed! %zu\n", segment->size);
    munmap(segment, segment->size);
}



static  void    remove_large_segment(t_block *block) {
    t_segment   *segment = block->segment_link;


    if (segment->next)
        segment->next->prev = segment->prev;

    if (segment->prev)
        segment->prev->next = segment->next;

    if (!segment->prev && segment->next)
        get_zone()->large = segment->next;

    if (!segment->prev && !segment->next)
        get_zone()->large = NULL;

    printf("Segment removed! %zu\n", segment->size);
    munmap(segment, segment->size);
}


void    free(void *ptr) {
    if (!ptr) return;

    t_block     *block = ((t_block *)ptr - 1);
    t_segment   *segment = block->segment_link;

    if (segment->type != 2) {
        merge_block(block);
        remove_segment_on_last_block(block);
        return;
    }

    remove_large_segment(block);
}
