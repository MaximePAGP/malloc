#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>

t_zone *get_zone(void);
size_t  align_size(size_t size);
void    ft_write(const char *str);
void	ft_putnbr_fd(int n, int fd);
void    print_split_block(t_block *block, t_block *new_block);

bool    can_split(t_block *block, size_t size) {
    if (!block)
        return (false);
    if (block->size >= (size + sizeof(t_block) + 1))
        return (true);
    return (false);
}

bool    can_fill(t_block *block, size_t size) {
    if (!block)
        return (false);
    if (block->size >= (size + sizeof(t_block) + 1) && !can_split(block, size))
        return (true);
    return (false);
}

void    split_block(t_block *block, size_t size) {
    if (!block)
        return;

    size = align_size(size);

    t_block *new_block = (t_block *)((char *)(block + 1) + size);

    new_block->size = (block->size - size - sizeof(t_block));
    new_block->is_used = false;
    new_block->segment_link = block->segment_link;
    new_block->next = block->next;
    new_block->prev = block;
    if (new_block->next)
        new_block->next->prev = new_block;

    block->size = size;
    block->next = new_block;

    if (DEBUG_TRACE) print_split_block(block, new_block);
}


t_block *get_unused_block(t_segment *segment) {
    t_block     *block = NULL;

    while (segment) {
        block = segment->blocks;
        while (block) {
            if (!block->is_used)
                return (block);
            block = block->next;
        }
        segment = segment->next;
    }

    return (NULL);
}


t_block *find_valid_block(t_segment *segment, size_t size) {
    if (!segment)
        return (NULL);

    t_segment *tmp = segment;
    while (tmp) {
        t_block *block = tmp->blocks;
        while (block) {
            if (!block->is_used && (can_fill(block, size) || can_split(block, size))) {
                return (block);
            }
            block = block->next;
        }
        tmp = tmp->next;
    }
    return (NULL);
}

