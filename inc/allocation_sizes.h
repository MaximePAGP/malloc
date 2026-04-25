#ifndef ALLOCATION_SIZES_H
#define ALLOCATION_SIZES_H

    #ifndef DEBUG_TRACE
        #define DEBUG_TRACE  0
    #endif 

    #ifndef TINY
        #define TINY  128
    #endif

    #ifndef SMALL
        #define SMALL  1048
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
