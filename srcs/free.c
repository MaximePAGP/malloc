
// The free() function deallocates the memory allocation pointed to by ptr. If ptr
// is a NULL pointer, no operation is performed.

// If there is an error, the malloc() and realloc() functions return a NULL pointer.

void    free(void *ptr) {
    if (!ptr) return;
    (void)ptr;
}
