#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdint.h>

t_zone *get_zone(void);
void    *align_address(void *ptr);


t_segment   *create_new_segment(size_t type) {
    t_segment   *seg = NULL;
    int         page_size = getpagesize();
    size_t      seg_size = (type + sizeof(t_block) + sizeof(t_segment));
    size_t      rounds_size = (((seg_size + page_size - 1) / page_size) * page_size);

    seg = mmap(NULL, rounds_size,
        PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE,
            -1, 0);

    if (seg == MAP_FAILED)
        return (NULL);
    
    printf("New segment! %zu\n", rounds_size);

    seg->buffer = align_address((void *)(seg + 1));
    seg->size = rounds_size;

    t_block *block = (t_block *)seg->buffer;
    
    block->size = (rounds_size - ((uintptr_t)seg->buffer - (uintptr_t)seg) - sizeof(t_block));
    block->is_used = false;
    block->next = NULL;
    block->prev = NULL;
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
        new_seg->type = 0;
        new_seg->next = zone->tiny;
        new_seg->prev = NULL;
        if (new_seg->next)
            new_seg->next->prev = new_seg;
        zone->tiny = new_seg;
    } else if (IS_SMALL(type)) {
        new_seg->type = 1;
        new_seg->next = zone->small;
        new_seg->prev = NULL;
        if (new_seg->next)
            new_seg->next->prev = new_seg;
        zone->small = new_seg;
    }
}


t_segment   *create_large_segment(size_t size) {
    t_segment   *seg;
    size_t      extra_size = 16;
    size_t      total_size = (sizeof(t_segment) + sizeof(t_block) + size + extra_size);

    seg = mmap(NULL, total_size,
        PROT_READ | PROT_WRITE,
        MAP_ANONYMOUS | MAP_PRIVATE,
        -1, 0);

    if (seg == MAP_FAILED)
        return (NULL);

    void *ptr = (void *)(seg + 1);
    ptr = align_address(ptr);

    t_block *block = (t_block *)ptr;


    
    block->size = (total_size - ((uintptr_t)block - (uintptr_t)seg) - sizeof(t_block));
    printf("New segment! %zu\n", total_size);

    block->is_used = false;
    block->next = NULL;
    block->prev = NULL;
    block->segment_link = seg;

    seg->blocks = block;
    seg->size = total_size;
    seg->type = large;
    seg->next = NULL;
    seg->prev = NULL;
    
    return (seg);
}