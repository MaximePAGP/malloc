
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
void    print_ptr_is_aligned(void *ptr);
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



void    *malloc(size_t size) {
    size_t  aligned_size = (size_t) align_mem((void *)size);

    if (IS_TINY(aligned_size)) {
        void *result = manage_tiny(aligned_size);
        // print_segment_informations(get_zone()->tiny);
        print_ptr_is_aligned(result);
       return (result);
    } else if (IS_LARGE(aligned_size)) {
        // write(1, "small" ,6);
        // preallocate one sement of large
    } else {
        // big allocation need to mmap on block
    }
    (void)zone;
    return (NULL);
}
