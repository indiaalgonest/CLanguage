#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *data = malloc(100 * sizeof(int));
    data[0] = 7;
    printf("First: %d\n", data[0]);
    return 0;
}
