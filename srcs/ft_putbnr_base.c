#include <limits.h>
#include <unistd.h>
#include <stdint.h>

static	size_t	ft_strlen(const char *str) {
	size_t	i;

	i = 0;
	while (str[i])
		i ++;
	return (i);
}

void    ft_putnbr_base_fd(uint64_t n, size_t range, size_t max, int fd, char *base) {
    uint64_t    nbr;
    size_t          base_len = ft_strlen(base);
    char            c;

    if (base_len < 2)
        return;

    if (max <= range)
        return;
    
    if (n < 0) {
        write(fd, "-", 1);
        nbr = (uint64_t)(-n);
    } else
        nbr = (uint64_t)n;

    if (nbr >= base_len)
        ft_putnbr_base_fd((nbr / base_len), range + 1, max, fd, base);

    c = base[nbr % base_len];
    write(fd, &c, 1);
}