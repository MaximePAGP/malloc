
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

void    show_alloc_mem(void);
void    print_hexa_address(void *start, void *end);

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
    size_t  i = 10;
    char    *test[i + 1];

    size_t x = 0;
    while (i > x) {
        test[x] = malloc(sizeof(char*) * 10);
        if (test[x]) strcpy(test[x], "sssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss\n\0");
        write(1, test[x], 64);
        x ++;
    }
    test[x] = NULL;
    show_alloc_mem();
    x = 0;
    while (i > x) {
        free(test[x]);
        x ++;
    }

}


void test(void) {
    size_t asked = 64;

    char *test = malloc(asked);
    char *smallTest = malloc(asked + asked);
    char *largeTest = malloc(asked*asked);
    
    show_alloc_mem();
    print_hexa_address(test, test + asked);
    write(1, "\n", 1);
    print_hexa_address(smallTest, smallTest + asked + asked);
    write(1, "\n", 1);
    print_hexa_address(largeTest, largeTest + asked * asked);
    write(1, "\n", 1);
}

void    tiny_has_100_allocations(void) {
    write(1, "############ tiny_has_100_allocations ########\n", 48);
    size_t length = 150;
    char *test[length];

    for (size_t i = 0; i < length; i++) {
        test[i] = malloc(64);
        print_ptr_is_aligned(test[i]);
    }
    
    show_alloc_mem();

    for (size_t i = 0; i < length; i++) {
        free(test[i]);
    }
    write(1, "###################################\n\n\n", 39);
}


void    small_has_100_allocations(void) {
    write(1, "############ small_has_100_allocations ########\n", 48);
    size_t length = 150;
    char *test[length];

    for (size_t i = 0; i < length; i++) {
        test[i] = malloc(512);
        print_ptr_is_aligned(test[i]);
    }
    
    show_alloc_mem();

    for (size_t i = 0; i < length; i++) {
        free(test[i]);
    }
    write(1, "###################################\n\n\n", 39);
}


void    large_has_one_allocation(void) {
    write(1, "############ large_has_100_allocations ########\n", 48);
    size_t length = 10;
    char *test[length];

    for (size_t i = 0; i < length; i++) {
        test[i] = malloc(513);
        print_ptr_is_aligned(test[i]);
    }
    
    show_alloc_mem();

    for (size_t i = 0; i < length; i++) {
        free(test[i]);
    }
    write(1, "###################################\n\n\n", 39);
}



int main(void) {
    // test_tiny();
    // test_small();
    // test_large();
    // test_free();

    tiny_has_100_allocations();
    small_has_100_allocations();
    large_has_one_allocation();

    return 0;
}
