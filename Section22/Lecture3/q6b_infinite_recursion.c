#include <stdio.h>

int count_down(int n) {
    return count_down(n + 1) + 1;     /* never stops: stack overflow */
}

int main(void) {
    printf("%d\n", count_down(0));
    return 0;
}
