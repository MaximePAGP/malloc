#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <unistd.h>


void    ft_write(const char *str);
void	ft_putnbr_fd(int n, int fd);
void    print_hexa_address(void *start, void *end);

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