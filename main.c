
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

void    print_ptr_is_aligned(void *ptr) {
    int     aligned = ((uintptr_t)ptr % 16) == 0;

    if (aligned == 0) {
        printf("%p is not aligned\n", ptr);
    }
}

void    show_alloc_mem(void);
void    print_hexa_address(void *start, void *end);
void    show_alloc_mem_ex(void);
void    show_alloc_mem_debug(void);


void test_tiny(void) {
    size_t  len = 11;    
    char *test[len];
    
    for (size_t i = 0; i < len; i++) {
        test[i] = malloc(64 * sizeof(char));
        strcpy(test[i], "sssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss\0");
        printf("%s\n", test[i]);
        print_ptr_is_aligned(test[i]);
    }

    for (size_t i = 0; i < len; i++) {
        free(test[i]);
    }
}

void test_small(void) {
    size_t  len = 150;    
    char *test[len];
    
    for (size_t i = 0; i < len; i++) {
        test[i] = malloc(412 * sizeof(char));
        strcpy(test[i], "ssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss\0");
        printf("%s\n", test[i]);
        print_ptr_is_aligned(test[i]);
    }

    for (size_t i = 0; i < len; i++) {
        free(test[i]);
    }
}

void test_large(void) {
    size_t  len = 150;    
    char *test[len];
    
    for (size_t i = 0; i < len; i++) {
        test[i] = malloc(1024 * sizeof(char));
        strcpy(test[i], "ssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss\0");
        printf("%s\n", test[i]);
        print_ptr_is_aligned(test[i]);
    }

    for (size_t i = 0; i < len; i++) {
        free(test[i]);
    }
}



void test_size_block(void) {
    size_t asked = 63;

    char *test = malloc(asked);
    char *smallTest = malloc(asked + asked);
    char *largeTest = malloc(asked * asked);
    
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
    write(1, "############ large_has_one_allocation ########\n", 48);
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


void *routine(void *arg)
{
    (void)arg;

    size_t length = 150;
    char *test[length];

    for (size_t i = 0; i < length; i++) {
        test[i] = malloc(10);
        strcpy(test[i], "coucouqw\0");
        print_ptr_is_aligned(test[i]);
        show_alloc_mem();
    }

    for (size_t i = 0; i < length; i++) {
        free(test[i]);
    }

    return NULL;
}

void test_threads(void) {
    size_t  len = 15;
    pthread_t th[len];

    write(1, "############ test_threads ########\n", 36);

    for (int i = 0; i < len; i++)
        pthread_create(&th[i], NULL, routine, NULL);

    for (int i = 0; i < len; i++)
        pthread_join(th[i], NULL);

    show_alloc_mem();

    write(1, "###################################\n\n\n", 39);
}


void    test_coalescing(void) {
    size_t  len = 10;
    char    *test[len];

    for (size_t i = 0; i < len; i++) {
        test[i] = malloc(sizeof(char) * 64);
        print_ptr_is_aligned(test[i]);
    }

    show_alloc_mem_debug();

    for (size_t i = 0; i < len; i++) {
        if (i % 2 == 0) free(test[i]);
    }

    show_alloc_mem_debug();
    free(test[3]);
    show_alloc_mem_debug();
    free(test[9]);
    show_alloc_mem_debug();
    free(test[5]);
    show_alloc_mem_debug();
    free(test[7]);
    free(test[1]);
}


void    test_show_alloc_mem_ex(void) {
    size_t len = 10;
    int *test[len];

    for (size_t i = 0; i < len; i++) {
        test[i] = malloc(sizeof(int));
        print_ptr_is_aligned(test[i]);

        *test[i] = i;
    }

    show_alloc_mem_ex();

    for (size_t i = 0; i < len; i++) {
        if (i % 2 == 0)
            free(test[i]);
    }

    free(test[3]);
    free(test[9]);
    free(test[5]);
    free(test[7]);
    free(test[1]);
}



void    test_realloc(void) {
    size_t  len = 10;
    char    *test[len];
    char    *template = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";

    for (size_t i = 0; i < len; i++) {
        test[i] = malloc(sizeof(char) * 64);
        if (!test[i])
            return;
        print_ptr_is_aligned(test[i]);
        strcpy(test[i], "coucou");
    }

    for (size_t i = 0; i < len; i++) {
        if (i % 2 == 0) {
            char *tmp = realloc(test[i], sizeof(char) * 128);
            if (tmp) {
                test[i] = tmp;
                print_ptr_is_aligned(test[i]);
                strcpy(test[i], template);
            }
        }
    }
    show_alloc_mem_debug();
    for (size_t i = 0; i < len; i++) {
        free(test[i]);
    }
    show_alloc_mem_debug();
}


int main(void) {
    // test_tiny();
    // test_small();
    // test_large();
    test_size_block();
    // test_threads();
    // tiny_has_100_allocations();
    // small_has_100_allocations();
    // large_has_one_allocation();
    // test_coalescing();
    // test_realloc();
    // test_show_alloc_mem_ex();
    return 0;
}
