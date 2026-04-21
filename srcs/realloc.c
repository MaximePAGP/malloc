#include "../inc/allocation_sizes.h"
#include "../inc/zone.h"

#include <stdlib.h>
#include <unistd.h>
#include <string.h>

t_zone *get_zone(void);
pthread_mutex_t *get_mutex(void);
void    *malloc(size_t size);
void    free(void *ptr);

void    *realloc(void *ptr, size_t size) {
    if (!ptr)
        return( malloc(size));

    if (size == 0) {
        free(ptr);
        return (NULL);
    }

    pthread_mutex_lock(get_mutex());
    t_block *block = ((t_block *)ptr - 1);

    if (block->size >= size) {
        pthread_mutex_unlock(get_mutex());
        return (ptr);
    }
    
    pthread_mutex_unlock(get_mutex());
    void *new_ptr = malloc(size);
    if (!new_ptr)
        return (NULL);
    pthread_mutex_lock(get_mutex());
    memcpy(new_ptr, ptr, block->size);
    pthread_mutex_unlock(get_mutex());
    free(ptr);

    return (new_ptr);
}