#include "memory.h"
#include <stdio.h>
#include <string.h>

// Simple test to demonstrate the allocator's functionality
int main() {
    printf("--- Testing my_malloc and my_free ---\n");
    char* str1 = (char*)my_malloc(20);
    if (str1) {
        strcpy(str1, "Hello, Malloc!");
        printf("Allocated and written: '%s'\n", str1);
        my_free(str1);
        printf("Memory freed.\n\n");
    } else {
        printf("my_malloc failed to allocate memory.\n");
    }

    printf("--- Testing my_calloc ---\n");
    int* numbers = (int*)my_calloc(5, sizeof(int));
    if (numbers) {
        printf("Allocated 5 ints using my_calloc. Checking if they are zeroed:\n");
        int is_zeroed = 1;
        for (int i = 0; i < 5; i++) {
            if (numbers[i] != 0) {
                is_zeroed = 0;
                break;
            }
        }
        if (is_zeroed) {
            printf("Success! All elements are zero.\n");
        } else {
            printf("Error! Not all elements are zero.\n");
        }
        my_free(numbers);
        printf("Memory freed.\n\n");
    } else {
        printf("my_calloc failed to allocate memory.\n");
    }

    printf("--- Testing my_realloc ---\n");
    char* str2 = (char*)my_malloc(15);
    if (str2) {
        strcpy(str2, "Initial text");
        printf("Initial string: '%s' (size 15)\n", str2);
        
        // Increase the size
        char* str3 = (char*)my_realloc(str2, 30);
        if (str3) {
            strcat(str3, " and more text");
            printf("After realloc: '%s' (size 30)\n", str3);
            my_free(str3);
            printf("Memory freed.\n");
        } else {
            printf("my_realloc failed to allocate memory.\n");
            my_free(str2);
        }
    } else {
          printf("my_malloc failed to allocate memory for realloc test.\n");
    }

    printf("\nAll tests completed.\n");
    return 0;
}