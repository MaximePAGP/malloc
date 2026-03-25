#include "../inc/zone.h"
#include "../inc/allocation_sizes.h"

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdint.h>

void    show_alloc_mem(void) {

}

void    print_ptr_is_aligned(void *ptr) {
    char    buf[64];
    int     aligned = ((uintptr_t)ptr % 16) == 0;

    buf[0] = aligned ? '1' : '0';
    buf[1] = '\n';
    write(1, buf, 2);
}



void    print_segment_informations(t_segment *seg) {
    char        *segment_sep = "====================\n";
    t_segment   *tmp = seg;
    size_t      i = 0;

    while (tmp) {
        size_t  mem_used = 0;
        size_t  mem_unused = 0;

        printf("%s", segment_sep);
        printf("Segment %ld\n", i);
        t_block *block = tmp->blocks;

        size_t x = 0;
        while (block) {
            x ++;
            if (!block->is_used)
                mem_unused += block->size;
            if (block->is_used)
                mem_used += block->size;
            block = block->next;
        }
        printf("Have %ld blocks \n\
            bytes usable %ld\n\
            bytes used %ld\n", x, mem_unused, mem_used);
        printf("%s", segment_sep);
        i ++;
        tmp = tmp->next;
    }
    printf("#########################\n");
    printf("#########################\n");
}