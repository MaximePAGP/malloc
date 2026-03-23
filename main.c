
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>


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
        i++;
    }

    strcpy(test1, "hello");
    strcpy(test2, "world");
    
    // printf("%s %s\n", test1, test2);
}


int main(void) {
    test_tiny();
    return 0;
}