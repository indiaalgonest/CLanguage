#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 20000000;
    int *a = malloc(n * sizeof(int));
    long sum = 0;
    for (int r = 0; r < 5; r++) {
        for (int i = 0; i < n; i++) a[i] = i + r;
        for (int i = 0; i < n; i++) sum += a[i];
    }
    printf("Sum: %ld\n", sum);
    free(a);
    return 0;
}
