
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"


#include <stdlib.h>

#include <unistd.h>

static t_zone zone = {0};

static t_segment *get_last_segment(t_segment *target_type) {
    if (!target_type)
        return (NULL);

    while (target_type->next)
        target_type = target_type->next;

    return (target_type);
}

static  void    add_new_segment(size_t size, e_sizes types) {
    if (types == tiny) {
        t_segment *last = get_last_segment(zone.tiny);
    

    } else if (types == tiny) {
        t_segment *last = get_last_segment(zone.small);
    }
}


static  void    *manage_tiny(size_t size) {
    void *ptr = NULL;

    if (!zone.tiny || zone.tiny->total_size >= size) {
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


void    *realloc(void *ptr, size_t size) {
    (void)ptr;
    (void)size;
    return (NULL);
}