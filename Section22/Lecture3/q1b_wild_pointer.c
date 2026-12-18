#include <stdio.h>

int main(void) {
    int *p;          /* wild pointer: no value given, holds a garbage address */
    // *p = 5;          /* BUG: writes to an unknown place */
    printf("%d\n", *p);
    return 0;
}
