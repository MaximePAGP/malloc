
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <stdlib.h>
#include <unistd.h>

t_zone *get_zone(void);
void    add_new_segment(size_t size, e_sizes types);

static  void    *manage_tiny(size_t size) {
    void    *ptr = NULL;
    t_zone  *zone = get_zone();

    if (!zone->tiny || zone->tiny->total_size >= size) {
        add_new_segment(size * 100, tiny);
    }
    return (ptr);
}

void    *malloc(size_t size) {
    if (IS_TINY(size)) {
        write(1, "tiny" ,5);
       return (manage_tiny(size));
    } else if (IS_LARGE(size)) {
        write(1, "small" ,6);
        // preallocate one sement of large
    } else {
        // big allocation need to mmap on block
    }
    (void)zone;
    return (NULL);
}
