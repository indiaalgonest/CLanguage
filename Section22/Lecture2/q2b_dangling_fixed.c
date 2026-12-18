#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof(int));
    *p = 7;
    free(p);
    p = NULL;         /* FIX: forget the old address */

    if (p == NULL) {
        printf("p is NULL, so we know not to use it\n");
    }
    free(p);          /* free(NULL) is safe, it does nothing */
    printf("done\n");
    return 0;
}
