#include <stdio.h>

void greet(void) {
    printf("Hello!\n");
}

int add(int a, int b) { return a + b; }
int multiply(int a, int b) { return a * b; }

int main(void) {
    void (*func_ptr)(void) = greet;    /* pointer to a function with no arguments */
    func_ptr();                        /* call greet() through the pointer        */

    int (*op)(int, int);               /* pointer to a function taking two ints   */
    op = add;
    printf("add(4, 5)      = %d\n", op(4, 5));
    op = multiply;                     /* same pointer, different function        */
    printf("multiply(4, 5) = %d\n", op(4, 5));
    return 0;
}
