#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdint.h>


void	ft_putnbr_fd(int n, int fd);
t_zone *get_zone(void);


void    print_hexa_address(void *ptr) {
    char        *base = "0123456789ABCDEF";
    uintptr_t   address = (uintptr_t)ptr;
    size_t      i = 0;

    write(1; "0x", 2);
    
}


void    show_alloc_mem(void) {
    t_zone  *zone = get_zone();

    
}


void    print_segment_informations(t_segment *seg) {
    t_segment   *tmp = seg;
    size_t      i = 0;

    while (tmp) {
        size_t  mem_used = 0;
        size_t  mem_unused = 0;

        write(1, "#########################\n", 27);
        write(1, "Segment: ", 10);
        ft_putnbr_fd((int)i, 1);
        write(1, "\n", 1);
        t_block *block = tmp->blocks;

        size_t x = 0;
        while (block) {
            x ++;
            if (!block->is_used)
                mem_unused += block->size;
            if (block->is_used)
                mem_used += block->size;
            block = block->next;
        }
        write(1, "Have ", 6);
        ft_putnbr_fd((int)x, 1);
        write(1, " block \n", 9);
        write(1, " bytes usable ", 15);
        ft_putnbr_fd((int)mem_unused, 1);
        write(1, "\nbytes used ", 13);
        ft_putnbr_fd((int)mem_unused, 1);
        write(1, "\n", 1);
        write(1, "#########################\n", 27);
        i ++;
        tmp = tmp->next;
    }
    write(1, "#########################\n", 27);
    write(1, "#########################\n", 27);
}