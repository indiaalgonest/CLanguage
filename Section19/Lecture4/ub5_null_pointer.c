#include <stdio.h>

int main(void) {
    int *ptr = NULL;
    printf("%d\n", *ptr);        /* Undefined Behavior */
    return 0;
}
