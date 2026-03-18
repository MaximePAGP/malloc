#include "../inc/zone.h"


t_zone *get_zone(void)
{
    static t_zone zone = {0};
    return &zone;
}


