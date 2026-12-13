#include <stdio.h>

#define SWAP(a, b) do { typeof(a) tmp = (a); (a) = (b); (b) = tmp; } while (0)

int main(void) {
    int x = 10;
    typeof(x) y = x;
    double p = 1.5, q = 2.5;
    SWAP(p, q);
    printf("y = %d, p = %.1f, q = %.1f\n", y, p, q);
    return 0;
}
