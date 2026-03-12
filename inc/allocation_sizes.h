#ifndef ALLOCATION_SIZES_H
#define ALLOCATION_SIZES_H

    #ifndef TINY
        #define TINY  64
    #endif

    #ifndef SMALL
        #define SMALL  512
    #endif

    #define IS_TINY(size) ((size) > 0 && (size) <= TINY_MAX)
    #define IS_SMALL(size) ((size) > TINY_MAX && (size) <= SMALL_MAX)
    #define IS_LARGE(size) ((size) > SMALL_MAX)


    typedef enum {
        tiny,
        small,
        large
    } e_sizes;

#endif
