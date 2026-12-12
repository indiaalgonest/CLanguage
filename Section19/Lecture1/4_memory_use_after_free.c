#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof(int));
    *p = 42;
    free(p);
    printf("Value: %d\n", *p);        /* bug: use after free */
    return 0;
}
