#include <stdio.h>
#include <limits.h>

int isNextBigger(int x) {
    return x + 1 > x;            /* relies on no overflow */
}

int main(void) {
    printf("%d\n", isNextBigger(INT_MAX));
    return 0;
}
