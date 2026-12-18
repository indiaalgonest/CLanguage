#include <stdio.h>
#include <stdlib.h>

int main(void) {
    /* 100 MB on the heap */
    char *big = malloc(100 * 1024 * 1024);
    if (big == NULL) {
        printf("heap request failed\n");
        return 1;
    }
    big[0] = 'A';
    printf("100 MB on the heap: worked\n");
    free(big);
    return 0;
}
