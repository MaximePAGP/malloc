#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>


void    ft_putnbr_base_fd(uint64_t n, size_t range, size_t max, int fd, char *base);
void	ft_putnbr_fd(int n, int fd);
t_zone  *get_zone(void);
void    ft_write(const char *str);
pthread_mutex_t *get_mutex(void);



    void    print_hexa_address(void *start, void *end) {
    char        *base = "0123456789ABCDEF";
    size_t      lenght_display = 5;
    uintptr_t   add_start = (uintptr_t)start;
    uintptr_t   add_end = (uintptr_t)end;


    if (!start) return;

    ft_write("0x");
    ft_putnbr_base_fd(add_start, 0, lenght_display ,1, base);
    
    if (!end) return;
    
    ft_write(" - ");
    ft_write("0x");
    ft_putnbr_base_fd(add_end, 0, lenght_display, 1, base);
}


static  void    print_bytes(size_t nb) {
    ft_write(" : ");
    ft_putnbr_fd(nb, 1);
    ft_write(" bytes\n");

}


static  size_t    compute_blocks_size_and_print_address(t_segment *segment, const char *announcement) {
    t_segment   *tmp = segment;
    size_t      total = 0;

    while (tmp) {
        ft_write(announcement);
        print_hexa_address(tmp ,NULL);
        ft_write("\n");
        t_block *block = tmp->blocks;
        size_t  x = 0;

        while (block) {

            if (!block->is_used) {
                block = block->next;
                continue;
            }
            x ++;
            void *start = (void *)(block + 1);
            void *end = (void *)((char *)start + block->size);
            
            print_hexa_address(start, end);
            print_bytes(block->size);
            total += block->size;
            block = block->next;
        }       
        // ft_write("Used blocks: ");
        // ft_putnbr_fd(x, 1);
        ft_write("\n");
        tmp = tmp->next;
    }
    
    return (total);
}


void    show_alloc_mem(void) {
    pthread_mutex_lock(get_mutex());
    t_zone  *zone = get_zone();
    size_t  total_size = 0;

    total_size += compute_blocks_size_and_print_address(zone->tiny, "TINY : ");
    total_size += compute_blocks_size_and_print_address(zone->small, "SMALL : ");
    total_size += compute_blocks_size_and_print_address(zone->large, "LARGE : ");

    ft_write("Total");
    print_bytes(total_size);
    pthread_mutex_unlock(get_mutex());
}


void    print_segment_informations(t_segment *seg) {
    t_segment   *tmp = seg;
    size_t      i = 0;

    while (tmp) {
        size_t  mem_used = 0;
        size_t  mem_unused = 0;

        ft_write("#########################\n");
        ft_write("Segment: ");
        ft_putnbr_fd((int)i, 1);
        ft_write("\n");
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
        ft_write("Have ");
        ft_putnbr_fd((int)x, 1);
        ft_write(" block \n");
        ft_write(" bytes usable ");
        ft_putnbr_fd((int)mem_unused, 1);
        ft_write("\nbytes used ");
        ft_putnbr_fd((int)mem_unused, 1);
        ft_write("\n");
        ft_write("#########################\n");
        i ++;
        tmp = tmp->next;
    }
    ft_write("#########################\n");
    ft_write("#########################\n");
}