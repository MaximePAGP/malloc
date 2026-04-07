
#include <string.h>
#include <unistd.h>

void    ft_write(const char *str) {
    write(1, str, strlen(str));
}