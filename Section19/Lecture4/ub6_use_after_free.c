#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *ptr = malloc(sizeof(int));
    free(ptr);
    *ptr = 10;                   /* Undefined Behavior */
    printf("done\n");
    return 0;
}
