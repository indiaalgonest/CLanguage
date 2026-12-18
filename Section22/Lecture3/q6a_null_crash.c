#include <stdio.h>

int main(void) {
    int *p = NULL;
    printf("about to write...\n");
    *p = 5;                 /* segmentation fault */
    printf("never printed\n");
    return 0;
}
