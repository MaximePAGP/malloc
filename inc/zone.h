#ifndef ZONE_H
#define ZONE_H

#include <stddef.h>

typedef struct s_block {
    size_t size;
    int is_free;
    struct s_block *next;
} t_block;

typedef struct s_segment {
    void *buffer;
    t_block *blocks;
    size_t total_size;
} t_segment;

typedef struct s_zone {
    t_segment tiny;
    t_segment small;
    t_segment large;
} t_zone;

#endif