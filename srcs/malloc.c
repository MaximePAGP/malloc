
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"


#include <stdlib.h>

#include <unistd.h>

static t_zone zone = {0};

static  void    create_segment(size_t size) {

}


static  void    *manage_tiny(size_t size) {
    void *ptr = NULL;

    if (!zone.tiny || zone.tiny->total_size >= size) {
        create_segment(size * 100);
    }
    return (ptr);
}

void    *malloc(size_t size) {
    if (size <= TINY) {
        write(1, "tiny" ,5);
       return (manage_tiny(size));
    } else if (size <= SMALL) {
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