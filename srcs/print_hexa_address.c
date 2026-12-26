#include <stdint.h>
#include <stddef.h>

void    ft_putnbr_base_fd(uint64_t n, size_t range, size_t max, int fd, char *base);
void    ft_write(const char *str);



void    print_hexa_address(void *start, void *end) {
    char        *base = "0123456789ABCDEF";
    size_t      lenght_display = 5;
    uintptr_t   add_start = (uintptr_t)start;
    uintptr_t   add_end = (uintptr_t)end;


    if (!start) return;

    ft_write("0x");
    ft_putnbr_base_fd(add_start, 0, lenght_display, 1, base);
    
    if (!end) return;
    
    ft_write(" - ");
    ft_write("0x");
    ft_putnbr_base_fd(add_end, 0, lenght_display, 1, base);
}
