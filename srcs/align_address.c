
#include <stdint.h>
#include <stddef.h>

void    *align_address(void *ptr) {
    return ((void *)(((uintptr_t)ptr + 15) & ~15));
}

size_t  align_size(size_t size) {
    return ((size + 15) & ~15);
}