#include <stdio.h>
int main(void) {
    int x = 3;
    if (x == 5) printf("x is 5\n"); else printf("x == 5 is false, x is still %d\n", x);
    if (x = 5)  printf("x = 5 is true, x is now %d\n", x);   /* bug: assignment */
    return 0;
}
