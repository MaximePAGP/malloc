#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdint.h>

t_zone *get_zone(void);
void    *align_mem(void *ptr);

t_segment   *create_new_segment(size_t type) {
    t_segment   *seg = NULL;
    int         page_size = getpagesize();
    size_t      seg_size = (((type + sizeof(t_block)) * 25) + sizeof(t_segment));
    size_t      rounds_size = (((seg_size + page_size - 1) / page_size) * page_size);

    seg = mmap(NULL, rounds_size,
        PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE,
            -1, 0);

    if (seg == MAP_FAILED)
        return (NULL);
    
    // printf("New segment!\n");

    seg->buffer = align_mem((void *)(seg + 1));

    t_block *block = (t_block *)seg->buffer;
    
    block->size = (rounds_size - ((uintptr_t)seg->buffer - (uintptr_t)seg) - sizeof(t_block));
    block->is_used = false;
    block->next = NULL;
    block->segment_link = seg;

    seg->blocks = block;
    seg->next = NULL;
    
    return (seg);
}

void    add_new_segment(size_t type) {
    t_zone      *zone = get_zone();
    t_segment   *new_seg = create_new_segment(type);
    
    if (!new_seg)
        return;

    if (IS_TINY(type)) {
        new_seg->next = zone->tiny;
        zone->tiny = new_seg;
    } else if (IS_SMALL(type)) {
        new_seg->next = zone->small;
        zone->small = new_seg;
    } else if (IS_LARGE(type)) {
        new_seg->next = zone->large;
        zone->large = new_seg;   
    }
}