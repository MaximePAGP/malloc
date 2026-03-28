
#include <stdint.h>

void    *align_address(void *ptr) {
    return ((void *)(((uintptr_t)ptr + 15) & ~15));
}