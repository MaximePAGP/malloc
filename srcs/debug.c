#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <unistd.h>


void            ft_write(const char *str);
void	        ft_putnbr_fd(int n, int fd);
void            print_hexa_address(void *start, void *end);
t_zone          *get_zone(void);
pthread_mutex_t *get_mutex(void);



void    print_segment_type(const char *type, size_t size) {
    ft_write("Create new ");
    ft_write(type);
    ft_write(" segment total size: ");
    ft_putnbr_fd(size, 1);
    ft_write("\n");
}



void    print_split_block(t_block *block, t_block *new_block) {
    void *block_start = (void *)(block + 1);
    void *new_block_start = (void *)(new_block + 1);
            

    ft_write("Split block : ");
    print_hexa_address(block_start, NULL);
    ft_write(" - size ");
    ft_putnbr_fd(block->size, 1);
    ft_write("\n");
    ft_write(" New block : ");
    print_hexa_address(new_block_start, NULL);
    ft_write(" - size ");
    ft_putnbr_fd(new_block->size, 1);
    ft_write("\n");
}


void    print_remove_segment(const char *type, size_t size) {
    ft_write("Delete segment ");
    ft_write(type);
    ft_write(" segment total size: ");
    ft_putnbr_fd(size, 1);
    ft_write("\n");
}


static  void print_block_debug(t_block *block) {
    ft_write("#### BLOCK ####\n");

    ft_write("ADDR      : ");
    print_hexa_address(block, NULL);
    ft_write("\n");

    ft_write("SIZE      : ");
    ft_putnbr_fd(block->size, 1);
    ft_write("\n");

    ft_write("ASKED SIZE: ");
    ft_putnbr_fd(block->asked_size, 1);
    ft_write("\n");

    ft_write("USED      : ");
    ft_write(block->is_used ? "YES" : "NO");
    ft_write("\n");

    ft_write("PREV      : ");
    print_hexa_address(block->prev, NULL);
    ft_write("\n");

    ft_write("NEXT      : ");
    print_hexa_address(block->next, NULL);
    ft_write("\n");

    ft_write("DATA PTR  : ");
    print_hexa_address((void *)(block + 1), NULL);
    ft_write("\n");

    ft_write("###############\n\n");
}



static   void    debug_print_segments(t_segment *segment, const char *name) {
    t_segment   *tmp = segment;

    while (tmp) {
        ft_write("========== ");
        ft_write(name);
        ft_write(" SEGMENT ==========\n");

        ft_write("SEGMENT ADDR : ");
        print_hexa_address(tmp, NULL);
        ft_write("\n\n");

        t_block *block = tmp->blocks;

        while (block) {
            print_block_debug(block);
            block = block->next;
        }

        ft_write("\n");
        tmp = tmp->next;
    }
}


void show_alloc_mem_debug(void) {
    pthread_mutex_lock(get_mutex());
    
    t_zone  *zone = get_zone();
    
    ft_write("\n=========== FULL MEMORY DEBUG ===========\n\n");

    debug_print_segments(zone->tiny, "TINY");
    debug_print_segments(zone->small, "SMALL");
    debug_print_segments(zone->large, "LARGE");

    ft_write("========================================\n");
    pthread_mutex_unlock(get_mutex());
}