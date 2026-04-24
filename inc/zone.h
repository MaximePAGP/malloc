#ifndef ZONE_H
#define ZONE_H

#include "allocation_sizes.h"

#include <stddef.h>
#include <stdbool.h>
#include <pthread.h>

typedef struct s_segment t_segment;
typedef struct s_block t_block;

typedef struct s_block {
    size_t          size;
    size_t          asked_size;
    bool            is_used;
    t_segment       *segment_link;
    struct s_block  *next;
    struct s_block  *prev;
} __attribute__((aligned(16))) t_block;

typedef struct s_segment {
    void            *buffer;
    t_block         *blocks;
    t_segment       *next;
    t_segment       *prev;
    size_t          size;
    e_sizes         type;
} t_segment;

typedef struct s_zone {
    t_segment       *tiny;
    t_segment       *small;
    t_segment       *large;
} t_zone;

extern t_zone zone;
extern pthread_mutex_t mutex;




#endif