#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdint.h>

t_zone *get_zone(void);
void    *align_address(void *ptr);
void	ft_putnbr_fd(int n, int fd);
void    ft_write(const char *str);
void    print_segment_type(const char *type, size_t size);

t_segment   *create_new_segment(size_t type) {
    t_segment   *seg = NULL;
    int         page_size = getpagesize();
    size_t      seg_size;

    if (type == TINY)
        seg_size = page_size * 4;
    else if (type == SMALL)
        seg_size = page_size * 265;
    else
        seg_size = type + sizeof(t_block) + sizeof(t_segment);

    size_t  rounds_size = (((seg_size + page_size - 1) / page_size) * page_size);

    seg = mmap(NULL, rounds_size,
        PROT_READ | PROT_WRITE,
        MAP_ANONYMOUS | MAP_PRIVATE,
        -1, 0);

    if (seg == MAP_FAILED)
        return (NULL);

    seg->buffer = align_address((void *)(seg + 1));

    seg->size = rounds_size;
    seg->next = NULL;
    seg->prev = NULL;

    
    t_block *block = (t_block *)seg->buffer;
    
    block->size = (rounds_size - ((uintptr_t)seg->buffer - (uintptr_t)seg) - sizeof(t_block));
    block->is_used = false;
    block->next = NULL;
    block->prev = NULL;

    seg->blocks = block;
    return (seg);
}

void    add_new_segment(size_t type) {
    t_zone      *zone = get_zone();
    t_segment   *new_seg = create_new_segment(type);

    if (!new_seg)
        return;

    new_seg->prev = NULL;

    if (IS_TINY(type)) {
        new_seg->type = tiny;
        new_seg->next = zone->tiny;
        if (zone->tiny)
            zone->tiny->prev = new_seg;
        zone->tiny = new_seg;
        if (DEBUG_TRACE) print_segment_type("TINY", new_seg->size);
    } else if (IS_SMALL(type)) {
        new_seg->type = small;
        new_seg->next = zone->small;
        if (zone->small)
            zone->small->prev = new_seg;
        zone->small = new_seg;
        if (DEBUG_TRACE) print_segment_type("SMALL", new_seg->size);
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

    if (DEBUG_TRACE) print_segment_type("LARGE", seg->size);

    seg->size = total_size;
    seg->type = large;
    seg->next = NULL;
    seg->prev = NULL;

    block->size = (total_size - ((uintptr_t)block - (uintptr_t)seg) - sizeof(t_block));
    block->is_used = true;
    block->next = NULL;
    block->prev = NULL;

    seg->blocks = block;

    return (seg);
}