#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    int which = argc > 1 ? atoi(argv[1]) : 0;
    if (which == 1) { int x = INT_MAX; x = x + 1; printf("%d\n", x); }          /* signed overflow */
    if (which == 2) { int a[3] = {1,2,3}; printf("%d\n", a[3 + argc]); }        /* out of bounds   */
    if (which == 3) { int z = argc - 2; printf("%d\n", 10 / z); }               /* divide by zero  */
    return 0;
}
