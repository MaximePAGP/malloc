#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <stdlib.h>
#include <unistd.h>

t_zone *get_zone(void);

void    *realloc(void *ptr, size_t size) {
    (void)ptr;
    (void)size;
    return (NULL);
}