#include <stdio.h>
struct S { char c; int i; double d; };
union  U { char c; int i; double d; };
int main(void) {
    printf("sizeof(struct S) = %zu\n", sizeof(struct S));
    printf("sizeof(union U)  = %zu\n", sizeof(union U));
    union U u; u.i = 65;
    printf("u.i = %d, then u.c = %c (same memory)\n", u.i, u.c);
    u.d = 2.5;
    printf("after u.d = 2.5, u.i is no longer 65 (it is %s)\n", u.i == 65 ? "65" : "overwritten");
    return 0;
}
