#include <stdio.h>

int main(void) {
    int a = 10;
    int b = 20;

    const int *p1 = &a;        /* value is locked, pointer is free   */
    int *const p2 = &a;        /* pointer is locked, value is free   */
    const int *const p3 = &a;  /* both are locked                    */

    p1 = &b;                   /* OK: p1 may point somewhere else    */
    *p2 = 11;                  /* OK: we may change the value        */

    printf("*p1 = %d\n", *p1);
    printf("*p2 = %d\n", *p2);
    printf("*p3 = %d\n", *p3);
    return 0;
}
