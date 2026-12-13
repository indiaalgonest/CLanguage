#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

/* Use nullptr when C23 is available, otherwise NULL */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ > 201710L
    #define NULL_PTR nullptr
    #define STD_NAME "C23"
#else
    #define NULL_PTR NULL
    #define STD_NAME "C99/C11/C17"
#endif

int main(void) {
    int *ptr = NULL_PTR;
    bool is_null = (ptr == NULL_PTR);
    printf("standard: %s, ptr is null: %d\n", STD_NAME, is_null);
    return 0;
}
