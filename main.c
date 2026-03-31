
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

    
    if (!test1 || !test2 || !test3) {
        return;
    }
    int i = 1;
    while (i < 150) {
        char *test3 = malloc(64 * sizeof(char));
        if (test3)
            print_ptr_is_aligned(test3);
        i++;
    }

    strcpy(test1, "hello");
    strcpy(test2, "world");
    
    printf("%s %s\n", test1, test2);
}

void test_small(void) {
    char *test1 = malloc(500 * sizeof(char));
    char *test2 = malloc(500 * sizeof(char));
    char *test3 = malloc(500 * sizeof(char));

    
    if (!test1 || !test2) {
        return;
    }
    int i = 1;
    while (i < 150) {
        char *test3 = malloc(500 * sizeof(char));
        if (test3)
            print_ptr_is_aligned(test3);
        i++;
    }

    strcpy(test1, "hello");
    strcpy(test2, "world");
    
    printf("%s %s\n", test1, test2);
}

void test_large(void) {
    char *test1 = malloc(1024 * sizeof(char));
    char *test2 = malloc(1024 * sizeof(char));
    char *test3 = malloc(1024 * sizeof(char));

    if (!test1 || !test2 || !test3) {
        return;
    }
    
    int i = 0;
    while (i < 1024) {
        test1[i] = 'a';
        test2[i] = 'b';
        test3[i] = 'c';
        i++;
    }
    test1[1023] = '\0';
    test2[1023] = '\0';
    test3[1023] = '\0';
    printf("%s\n %s\n %s\n", test1, test2, test3);
}


void    test_free(void) {
    char *test1 = malloc(10 * sizeof(char));
    // char *test2 = malloc(64 * sizeof(char));

    // char *test2 = malloc(64 * sizeof(char));
    // char *test3 = malloc(64 * sizeof(char));

    
    // if (!test1 || !test2 || !test3) {
    //     return;
    // }
    
    // strcpy(test1, "hello");
    // strcpy(test2, "world");
    
    // printf("%s %s\n", test1, test2);

    // free(test1);
    // free(test2);
    free(test1);
}


int main(void) {
    // test_tiny();
    // test_small();
    // test_large();
    test_free();
    return 0;
}