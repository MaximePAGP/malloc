
#include <stdint.h>

void    *align_mem(void *ptr) {
    return ((void *)(((uintptr_t)ptr + 15) & ~15));
}