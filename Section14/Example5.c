/* Section 14, Lecture 5 -  demo: Unions
   Steps: 1 Type it  2 Size  3 Overwrite  4 Compare with struct  5 Overwritten value
   Compile: gcc -Wall -Wextra lecture5_union_demo.c -o demo
   Run:     ./demo */
#include <stdio.h>

/* Step 1: all members share the SAME memory */
union Data {
    int i;
    float f;
    char str[20];
};

/* Step 4: a structure with the same members, for comparison */
struct SData {
    int i;
    float f;
    char str[20];
};

int main() {
    union Data d;
    struct SData s;

    /* Step 2: size of the union = size of its largest member (str, 20 bytes) */
    printf("Size of union  : %zu bytes\n", sizeof(d));

    /* Step 3: store one value at a time, print it right after storing */
    d.i = 100;
    printf("i = %d\n", d.i);

    d.f = 99.99;
    printf("f = %.2f\n", d.f);

    /* Step 5: d.f was stored last, so d.i now holds leftover bits of the float.
       The exact number can differ by system - it is NOT 100 any more. */
    printf("i after storing f = %d  (overwritten, unreliable)\n", d.i);

    /* Step 4: structure keeps every member separately, so it is bigger */
    printf("\nSize of struct : %zu bytes\n", sizeof(s));

    s.i = 100;
    s.f = 99.99f;
    printf("struct i = %d, f = %.2f  (both still valid)\n", s.i, s.f);

    return 0;
}