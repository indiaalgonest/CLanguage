#include <stdio.h>
#include <limits.h>

int main(void) {
    int x = INT_MAX;
    x = x + 1;                   /* Undefined Behavior */
    printf("%d\n", x);
    return 0;
}
