#include <stdio.h>

int main(void) {
    int zero = 0;
    int a = 10 / zero;           /* Undefined Behavior */
    printf("%d\n", a);
    return 0;
}
