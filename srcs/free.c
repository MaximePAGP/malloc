#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <sys/mman.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

t_zone      *get_zone(void);
pthread_mutex_t *get_mutex(void);
void        ft_putnbr_fd(int n, int fd);
void        print_segment_informations(t_segment *seg);
void        print_remove_segment(const char *type, size_t size);

static  bool    is_segment_empty(t_segment *seg) {
    t_block *b = seg->blocks;
    while (b) {
        if (b->is_used)
            return (false);
        b = b->next;
    }
    return (true);
}



static    t_segment   *find_segment(void *ptr) {
    t_segment   *seg;

    seg = get_zone()->tiny;
    while (seg) {
        if (ptr > seg->buffer && ptr < (void *) ((char *)seg->buffer + seg->size))
            return (seg);
        seg = seg->next;
    }

    seg = get_zone()->small;
    while (seg) {
        if (ptr > seg->buffer && ptr < (void *) ((char *)seg->buffer + seg->size))
            return (seg);
        seg = seg->next;
    }

    seg = get_zone()->large;
    while (seg) {
        if (ptr > seg->buffer && ptr < (void *) ((char *)seg->buffer + seg->size))
            return (seg);
        seg = seg->next;
    }

    return (NULL);
}


static  void    merge_block(t_block *block) {
    if (!block)
        return;

    

    block->is_used = false;

    if (block->prev && !block->prev->is_used) {
        t_block *prev = block->prev;

        prev->size += (sizeof(t_block) + block->size);
        prev->next = block->next;

        if (block->next)
            block->next->prev = prev;

        block = prev;
    }

    while (block->next && !block->next->is_used) {
        t_block *next = block->next;

        block->size += (sizeof(t_block) + next->size);
        block->next = next->next;

        if (block->next)
            block->next->prev = block;
    }

    if (!block->prev)
        if (find_segment((void *)block))
            find_segment((void *)block)->blocks = block;
}



static  void    remove_segment_on_last_block(t_segment *segment) {
    if (!segment || !is_segment_empty(segment))
        return;

    if (segment->type == tiny && !segment->next && !segment->prev)
        return;
    if (segment->type == small && !segment->next && !segment->prev)
        return;

    t_zone *zone = get_zone();

    size_t size = segment->size;
    int type = segment->type;

    if (segment->prev)
        segment->prev->next = segment->next;
    else {
        if (type == tiny)
            zone->tiny = segment->next;
        else if (type == small)
            zone->small = segment->next;
    }

    if (segment->next)
        segment->next->prev = segment->prev;

    char *char_type = (segment->type == tiny) ? "TINY" : "SMALL"; 

    if (DEBUG_TRACE) print_remove_segment(char_type, segment->size);

    munmap(segment, size);
}



static  void    remove_large_segment(t_block *block) {
    t_segment   *segment = find_segment((void *)block);

    if (!segment) return;

    if (segment->next)
        segment->next->prev = segment->prev;
    if (segment->prev)
        segment->prev->next = segment->next;
    if (!segment->prev && segment->next)
        get_zone()->large = segment->next;
    if (!segment->prev && !segment->next)
        get_zone()->large = NULL;

    size_t size = segment->size;

    if (DEBUG_TRACE) print_remove_segment("LARGE", segment->size);
    munmap(segment, size);
}


void    count_segment_and_block(t_segment *segment) {
    size_t      i = 0;
    t_segment   *tmp = segment;

    while (tmp) {
        i ++;
        size_t x = 0;
        t_block * block_tmp = tmp->blocks;
        write(1, "########### segment ", 21);
        ft_putnbr_fd(i, 1);
        write(1, " ###########\n", 14);
        while (block_tmp) {
            block_tmp = block_tmp->next;
            x ++;
        }
        write(1, "have ", 6);
        ft_putnbr_fd(x, 1);
        write(1, " blocks\n", 9);
        write(1, "###########\n", 13);

        tmp = tmp->next;
    }
    ft_putnbr_fd(i, 1);
    write(1, " :total segments \n ", 20);
}



static  bool    ptr_is_valid(void *ptr) {
    t_zone      *zone = get_zone();
    t_block     *block = ((t_block *)ptr - 1);
    t_segment   *seg;

    seg = zone->tiny;
    while (seg) {
        uintptr_t start = (uintptr_t)seg;
        uintptr_t end = (start + seg->size);
        if ((uintptr_t) block >= start && (uintptr_t)block < end)
            return (true);
        seg = seg->next;
    }

    seg = zone->small;
    while (seg) {
        uintptr_t start = (uintptr_t)seg;
        uintptr_t end = (start + seg->size);
        if ((uintptr_t) block >= start && (uintptr_t)block < end)
            return (true);
        seg = seg->next;
    }

    seg = zone->large;
    while (seg) {
        uintptr_t start = (uintptr_t)seg;
        uintptr_t end = (start + seg->size);
        if ((uintptr_t) block >= start && (uintptr_t)block < end)
            return (true);
        seg = seg->next;
    }

    return (false);
}


void    free(void *ptr) {
    if (!ptr) return;
    pthread_mutex_lock(get_mutex());

    if (!ptr_is_valid(ptr)) {
        pthread_mutex_unlock(get_mutex());
        return;
    }
    
    t_block     *block = ((t_block *)ptr - 1);
    t_segment   *segment = find_segment(ptr);

    if (!segment) {
        pthread_mutex_unlock(get_mutex());
        return;
    }
    
    if (segment->type != large) {
        merge_block(block);
        remove_segment_on_last_block(segment);
        pthread_mutex_unlock(get_mutex());
        return;
    }
    remove_large_segment(block);
    pthread_mutex_unlock(get_mutex());
}