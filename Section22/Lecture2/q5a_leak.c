#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *data = malloc(10 * sizeof(int));   /* 40 bytes */
    data[0] = 1;
    printf("data[0] = %d\n", data[0]);
    return 0;                               /* BUG: no free(data) */
}
