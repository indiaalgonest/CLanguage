#include <stdio.h>

static void helper(void) {          /* static: private to a.c */
    printf("helper runs\n");
}

void visible(void) {                /* normal: other files can call it */
    printf("visible runs\n");
    helper();
}

int main(void) {
    visible();
    helper();          /* ERROR: helper is static in a.c */
    return 0;
}
