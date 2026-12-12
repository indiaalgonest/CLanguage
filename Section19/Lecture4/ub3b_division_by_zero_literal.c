#include <stdio.h>

int main(void) {
    int a = 10 / 0;              /* Undefined Behavior */
    printf("%d\n", a);
    return 0;
}
