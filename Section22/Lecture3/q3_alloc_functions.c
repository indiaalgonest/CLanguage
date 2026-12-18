#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *a = calloc(3, sizeof(int));        /* 3 ints, all zero */
    if (a == NULL) return 1;

    a[0] = 10; a[1] = 20; a[2] = 30;

    int *bigger = realloc(a, 6 * sizeof(int));   /* grow to 6 ints */
    if (bigger == NULL) {                        /* old block is still valid */
        free(a);
        return 1;
    }
    a = bigger;
    a[3] = 40; a[4] = 50; a[5] = 60;

    for (int i = 0; i < 6; i++) printf("%d ", a[i]);
    printf("\n");

    free(a);                                     /* release the memory */
    return 0;
}
