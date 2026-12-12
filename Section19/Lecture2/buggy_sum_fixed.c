#include <stdio.h>

int sumTo(int n) {
    int total = 0;
    for (int i = 1; i <= n; i++) {
        total = total + i;
    }
    return total;
}

int main(void) {
    int n = 5;
    int result = sumTo(n);
    printf("Sum of 1 to %d = %d\n", n, result);
    return 0;
}
