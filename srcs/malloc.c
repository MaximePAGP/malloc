
#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <stdlib.h>
#include <unistd.h>

t_zone      *get_zone(void);
pthread_mutex_t *get_mutex(void);
t_block     *find_valid_block(t_segment *segment, size_t size);
t_block     *get_unused_block(t_segment *segment);
t_segment   *create_large_segment(size_t size);

size_t  align_size(size_t size);

void    add_new_segment(size_t type);
void    split_block(t_block *block, size_t size);
void    print_segment_informations(t_segment *seg);
void    *align_address(void *ptr);
void    ft_write(const char *str);
void    show_alloc_mem_debug(void);

bool    can_split(t_block *block, size_t size);
bool    can_fill(t_block *block, size_t size);
void	ft_putnbr_fd(int n, int fd);

static  void    *manage_tiny(size_t aligned_size, size_t asked_size) {
    t_block *block = NULL;
    t_zone  *zone = get_zone();

    block = find_valid_block(zone->tiny, aligned_size);
    if (!zone->tiny || !block) {
        add_new_segment(TINY);
        block = get_unused_block(get_zone()->tiny);
    }

    if (!block)
        return (NULL);

    if (can_split(block, aligned_size))
        split_block(block, aligned_size);
    
    block->asked_size = asked_size;
    block->is_used = true;

    return (block + 1);
}


static  void    *manage_small(size_t aligned_size, size_t asked_size) {
    t_block *block = NULL;
    t_zone  *zone = get_zone();

    block = find_valid_block(zone->small, aligned_size);

    if (!zone->small || !block) {
        add_new_segment(SMALL);
        block = get_unused_block(get_zone()->small);
    }

    if (!block)
        return (NULL);

    if (can_split(block, aligned_size))
        split_block(block, aligned_size);

    block->asked_size = asked_size;
    block->is_used = true;

    return (block + 1);
}


static  void    *manage_large(size_t aligned_size, size_t asked_size) {
    t_zone      *zone = get_zone();
    t_segment   *seg = create_large_segment(aligned_size);

    if (!seg)
        return (NULL);

    seg->next = zone->large;
    seg->prev = NULL;

    if (zone->large)
        zone->large->prev = seg;

    zone->large = seg;

    t_block *block = seg->blocks;
    block->is_used = true;
    block->asked_size = asked_size;

    return (block + 1);
}

void    *malloc(size_t size) {
    pthread_mutex_lock(get_mutex());
    void    *result = NULL;
    size_t  aligned_size = align_size(size);
    
    if (IS_TINY(aligned_size)) {
        result = manage_tiny(aligned_size, size);
        // print_segment_informations(get_zone()->tiny);
    } else if (IS_SMALL(aligned_size)) {
        result = manage_small(aligned_size, size);
        // print_segment_informations(get_zone()->small);
    } else if (IS_LARGE(aligned_size)) {
        result = manage_large(aligned_size, size);
        //print_segment_informations(get_zone()->large);
    }

    pthread_mutex_unlock(get_mutex());
    return (result);
}
