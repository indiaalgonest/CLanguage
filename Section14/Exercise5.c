/* Exercise 5: Union - int, float or char, one at a time
   Compile: gcc -Wall -Wextra exercise5_union.c -o ex5
   Note: the "after overwrite" lines read a member that was NOT the last one
   written. That is unreliable by design; the exact numbers can differ. */
#include <stdio.h>

union Value {
    int i;
    float f;
    char c;
};

int main() {
    union Value v;

    printf("Size of union: %zu bytes\n\n", sizeof(v));

    v.i = 65;
    printf("After v.i = 65     -> i = %d\n", v.i);

    v.f = 3.14f;
    printf("After v.f = 3.14   -> f = %.2f\n", v.f);
    printf("                      i = %d  (overwritten, not reliable)\n", v.i);

    v.c = 'A';
    printf("After v.c = 'A'    -> c = %c\n", v.c);
    printf("                      f = %f  (overwritten, not reliable)\n", v.f);

    return 0;
}

