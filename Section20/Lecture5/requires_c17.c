#include <stdio.h>

/* This project requires C17 or newer */
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ < 201710L
    #error "This project requires C17 or newer. Compile with -std=c17."
#endif

int main(void) {
    printf("C17 or newer: OK (%ldL)\n", (long)__STDC_VERSION__);
    return 0;
}
