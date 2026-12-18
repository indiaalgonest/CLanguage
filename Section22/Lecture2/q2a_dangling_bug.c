#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof(int));
    *p = 7;
    free(p);          /* memory given back, but p still holds the old address */
    *p = 9;           /* BUG: p is a dangling pointer */
    printf("done\n");
    return 0;
}
