#include <stdio.h>
int main(void) {
    int n = 42;
    int *p = &n;
    printf("n = %d, *p = %d\n", n, *p);
    *p = 99;                       /* change n through the pointer */
    printf("after *p = 99, n = %d\n", n);
    printf("p holds the address of n: %s\n", p == &n ? "yes" : "no");
    return 0;
}
