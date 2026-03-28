
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void    print_ptr_is_aligned(void *ptr) {
    int     aligned = ((uintptr_t)ptr % 16) == 0;

    if (aligned == 0) {
        printf("%p is not aligned\n", ptr);
    }
}



void test_tiny(void) {
    char *test1 = malloc(64 * sizeof(char));
    char *test2 = malloc(64 * sizeof(char));
    char *test3 = malloc(64 * sizeof(char));

    
    if (test1 == NULL || test2 == NULL) {
        return;
    }
    int i = 1;
    while (i < 150) {
        char *test3 = malloc(64 * sizeof(char));
        print_ptr_is_aligned(test3);
        i++;
    }

    strcpy(test1, "hello");
    strcpy(test2, "world");
    
    // printf("%s %s\n", test1, test2);
}

void test_small(void) {
    char *test1 = malloc(500 * sizeof(char));
    char *test2 = malloc(500 * sizeof(char));
    char *test3 = malloc(500 * sizeof(char));

    
    if (test1 == NULL || test2 == NULL) {
        return;
    }
    int i = 1;
    while (i < 150) {
        char *test3 = malloc(500 * sizeof(char));
        print_ptr_is_aligned(test3);
        i++;
    }

    strcpy(test1, "hello");
    strcpy(test2, "world");
    
    // printf("%s %s\n", test1, test2);
}


int main(void) {
    test_tiny();
    test_small();
    return 0;
}