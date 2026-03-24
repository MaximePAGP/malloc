#ifndef ALLOCATION_SIZES_H
#define ALLOCATION_SIZES_H

    #ifndef TINY
        #define TINY  64
    #endif

    #ifndef SMALL
        #define SMALL  512
    #endif

    #ifndef NB_BLOCKS
        #define NB_BLOCKS  50
    #endif

    #define IS_TINY(size) ((size) > 0 && (size) <= TINY)
    #define IS_SMALL(size) ((size) > TINY && (size) <= SMALL)
    #define IS_LARGE(size) ((size) > SMALL)


    typedef enum {
        tiny,
        small,
        large
    } e_sizes;

#endif
