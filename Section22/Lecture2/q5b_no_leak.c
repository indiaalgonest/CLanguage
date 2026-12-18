#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *data = malloc(10 * sizeof(int));
    data[0] = 1;
    printf("data[0] = %d\n", data[0]);
    free(data);                             /* FIX: give the memory back */
    return 0;
}
