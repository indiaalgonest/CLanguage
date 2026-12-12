#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *numbers = malloc(5 * sizeof(int));
    for (int i = 0; i <= 5; i++) {
        numbers[i] = i * 10;
    }
    printf("Last: %d\n", numbers[4]);
    free(numbers);
    return 0;
}
