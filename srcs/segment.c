#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>

t_zone *get_zone(void);

t_segment *get_last_segment(t_segment *target_type) {
    if (!target_type)
        return (NULL);

    while (target_type->next)
        target_type = target_type->next;

    return (target_type);
}

void    add_new_segment(size_t size, e_sizes types) {
    t_zone  *zone = get_zone();
    (void)size;
    if (types == tiny) {
        t_segment *last = get_last_segment(zone->tiny);
        (void)last;
    } else if (types == tiny) {
        t_segment *last = get_last_segment(zone->small);
        (void)last;
    }
}