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
void    print_hexa_address(void *start, void *end);


static  void    print_hex_dump(void *ptr, size_t size) {
    unsigned char   *data = (unsigned char *)ptr;
    size_t          i = 0;
    char            *base = "0123456789ABCDEF";
    size_t          base_len = strlen(base);

    while (i < size) {
        size_t j = 0;

        ft_write("0x");
        ft_putnbr_base_fd((uintptr_t)(data + i), 0, 8, 1, base);
        ft_write(" : ");

        while (j < base_len && (i + j) < size) {
            unsigned char byte = data[i + j];

            if (byte < base_len)
                ft_write("0");

            ft_putnbr_base_fd(byte, 0, 2, 1, base);
            ft_write(" ");
            j ++;
        }

        while (j < base_len) {
            ft_write("   ");
            j ++;
        }

        ft_write(" | ");
        j = 0;
        while (j < base_len && (i + j) < size) {
            unsigned char c = data[i + j];

            if (c >= ' ' && c <= '~')
                write(1, &c, 1);
            else
                ft_write(".");

            j ++;
        }

        ft_write("\n");
        i += base_len;
    }
}



static  void    print_bytes(size_t nb) {
    ft_write(" : ");
    ft_putnbr_fd(nb, 1);
    ft_write(" bytes\n");

}


static  size_t  compute_blocks_size_and_print_address_ex(t_segment *segment, const char *announcement) {
    t_segment   *tmp = segment;
    size_t      total = 0;

    while (tmp) {
        ft_write(announcement);
        print_hexa_address(tmp, NULL);
        ft_write("\n");

        t_block *block = tmp->blocks;

        while (block) {
            if (block->is_used) {
                void *start = (void *)(block + 1);
                void *end = (void *)((char *)start + block->size);

                print_hexa_address(start, end);
                print_bytes(block->asked_size);

                size_t dump_size = block->size > 128 ? 128 : block->size;
                print_hex_dump(start, dump_size);

                total += block->asked_size;
            }
            block = block->next;
        }
        ft_write("\n");
        tmp = tmp->next;
    }

    return (total);
}


void    show_alloc_mem_ex(void) {
    pthread_mutex_lock(get_mutex());

    t_zone *zone = get_zone();
    size_t total_size = 0;

    ft_write("=========== show_alloc_mem_ex ===========\n");

    total_size += compute_blocks_size_and_print_address_ex(zone->tiny, "TINY : ");
    total_size += compute_blocks_size_and_print_address_ex(zone->small, "SMALL : ");
    total_size += compute_blocks_size_and_print_address_ex(zone->large, "LARGE : ");

    ft_write("Total");
    print_bytes(total_size);

    ft_write("=========================================\n");

    pthread_mutex_unlock(get_mutex());
}