
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"


#include <stdlib.h>


static t_zone zone = {0};

void    *malloc(size_t size) {
    (void)size;
    (void)zone;
    return (NULL);
}


void    *realloc(void *ptr, size_t size) {
    (void)ptr;
    (void)size;
    return (NULL);
}