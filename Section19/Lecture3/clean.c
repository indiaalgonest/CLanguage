#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *data = malloc(5 * sizeof(int));
    for (int i = 0; i < 5; i++) data[i] = i * 10;
    printf("Last: %d\n", data[4]);
    free(data);
    return 0;
}
