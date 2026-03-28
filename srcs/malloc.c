
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <stdlib.h>
#include <unistd.h>

t_zone *get_zone(void);
t_block *find_valid_block(t_segment *segment, size_t size);
t_block *get_unused_block(t_segment *segment);
void    add_new_segment(size_t type);
void    split_block(t_block *block, size_t size);
void    print_segment_informations(t_segment *seg);
bool    can_split(t_block *block, size_t size);
bool    can_fill(t_block *block, size_t size);
void    *align_mem(void *ptr);

static  void    *manage_tiny(size_t size) {
    t_block *block = NULL;
    t_zone  *zone = get_zone();

    block = find_valid_block(zone->tiny, size);

    if (!zone->tiny || !block) {
        add_new_segment(TINY);
        block = get_unused_block(get_zone()->tiny);
    }

    if (!block)
        return (NULL);

    if (can_split(block, size))
        split_block(block, size);

    block->is_used = true;

    return (block + 1);
}


static  void    *manage_small(size_t size) {
    t_block *block = NULL;
    t_zone  *zone = get_zone();

    block = find_valid_block(zone->small, size);

    if (!zone->small || !block) {
        add_new_segment(SMALL);
        block = get_unused_block(get_zone()->small);
    }

    if (!block)
        return (NULL);

    if (can_split(block, size))
        split_block(block, size);

    block->is_used = true;

    return (block + 1);
}


void    *malloc(size_t size) {

    if (IS_TINY(size)) {
        void *result = manage_tiny(size);
        // print_segment_informations(get_zone()->tiny);
       return (result);
    } else if (IS_SMALL(size)) {
        void *result = manage_small(size);
        print_segment_informations(get_zone()->small);
       return (result);
    } else if (IS_LARGE(size)) {
    //     void *result = manage_large(size);
    //     print_segment_informations(get_zone()->large);
    //    return (result);
    }

    return (NULL);
}
