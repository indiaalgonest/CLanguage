#include <stdio.h>

int main(void) {
    /* 100 MB on the stack (the stack is only about 8 MB) */
    volatile char big[100 * 1024 * 1024];
    big[0] = 'A';
    printf("100 MB on the stack: worked\n");
    return 0;
}
