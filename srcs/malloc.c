
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <stdlib.h>
#include <unistd.h>

t_zone *get_zone(void);
void    add_new_segment(size_t size);
t_block *get_unused_block(t_segment *segment);
void    split_block(t_block *block, size_t size);
bool    can_fill(t_block *block, size_t size);

static  void    *manage_tiny(size_t size) {
    t_block *block = NULL;
    t_zone  *zone = get_zone();

    block = get_unused_block(zone->tiny);

    if (!zone->tiny || !block || !can_fill(block, size)) {
        add_new_segment(size);
        block = get_unused_block(zone->tiny);
    }

    if (!block)
        return (NULL);

    if (can_fill(block, size))
        split_block(block, size);

    block->is_used = true;

    return (block + 1);
}

void    *malloc(size_t size) {
    if (IS_TINY(size)) {
        // write(1, "tiny" ,5);
       return (manage_tiny(size));
    } else if (IS_LARGE(size)) {
        // write(1, "small" ,6);
        // preallocate one sement of large
    } else {
        // big allocation need to mmap on block
    }
    (void)zone;
    return (NULL);
}
