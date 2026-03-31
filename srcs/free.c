#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <sys/mman.h>
#include <stdio.h>
#include <unistd.h>

t_zone      *get_zone(void);
void        ft_putnbr_fd(int n, int fd);
void        print_segment_informations(t_segment *seg);

static    void    merge_block(t_block *block) {
    if (!block)
        return;

    if (block->next && !block->next->is_used) {
        block->size += (sizeof(t_block) + block->next->size);
        block->next = block->next->next;
        if (block->next)
            block->next->prev = block;
    }

    if (block->prev && !block->prev->is_used) {
        block->prev->size += (sizeof(t_block) + block->size);
        block->prev->next = block->next;
        if (block->next)
            block->next->prev = block->prev;
        // block = block->prev;
    }

    block->is_used = false;
}


static  void    remove_segment_on_last_block(t_block *block) {
    t_segment   *segment = block->segment_link;
    t_block     *current_block = segment->blocks;
    size_t      i = 0;

    while (current_block) {
        i++;
        current_block = current_block->next;
    }

    if (i != 1) return;

    if (segment->next)
        segment->next->prev = segment->prev;
    if (segment->prev)
        segment->prev->next = segment->next;

    if (segment->type == tiny) {
        if (!segment->prev && segment->next)
            get_zone()->tiny = segment->next;
        if (!segment->prev && !segment->next)
            get_zone()->tiny = NULL;
    } else if (segment->type == tiny) {
        if (!segment->prev && segment->next)
            get_zone()->small = segment->next;
        if (!segment->prev && !segment->next)
            get_zone()->small = NULL;
    }

    write(1, "Segment removed ", 17);
    if (segment->type == tiny) write(1, "tiny ", 6);
    if (segment->type == small) write(1, "small ", 7);
    ft_putnbr_fd(segment->size, 1);
    write(1, "\n", 1);

    munmap(segment, segment->size);
}



static  void    remove_large_segment(t_block *block) {
    t_segment   *segment = block->segment_link;


    if (segment->next)
        segment->next->prev = segment->prev;

    if (segment->prev)
        segment->prev->next = segment->next;

    if (!segment->prev && segment->next)
        get_zone()->large = segment->next;

    if (!segment->prev && !segment->next)
        get_zone()->large = NULL;

    write(1, "Segment removed ", 17);
    ft_putnbr_fd(segment->size, 1);
    write(1, "\n", 1);
    
    munmap(segment, segment->size);
}


void    count_segment_and_block(t_segment *segment) {
    size_t      i = 0;
    t_segment   *tmp = segment;

    while (tmp) {
        i ++;
        size_t x = 0;
        t_block * block_tmp = tmp->blocks;
        while (block_tmp) {
            block_tmp = block_tmp->next;
            x ++;
        }
        write(1, "have ", 6);
        ft_putnbr_fd(x, 1);
        write(1, " blocks\n", 9);

        tmp = tmp->next;
    }
    ft_putnbr_fd(i, 1);
    write(1, " :total segments \n ", 20);
}


void    free(void *ptr) {
    if (!ptr) return;

    t_block     *block = ((t_block *)ptr - 1);
    t_segment   *segment = block->segment_link;
    if (segment->type != 2) {
        merge_block(block);
        remove_segment_on_last_block(block);
        return;
    }

    remove_large_segment(block);
    count_segment_and_block(get_zone()->large);
}
