#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *wild = NULL;               /* never leave a pointer uninitialised */
    int *null_ptr = NULL;           /* null pointer: points to nothing     */
    int *dangling = malloc(sizeof(int));

    free(dangling);                 /* dangling: memory is gone            */
    dangling = NULL;                /* best practice: reset to NULL        */

    if (wild == NULL)     printf("wild pointer fixed: starts as NULL\n");
    if (null_ptr == NULL) printf("null pointer: safe to test\n");
    if (dangling == NULL) printf("dangling pointer fixed: reset to NULL\n");
    return 0;
}
