#include <stdio.h>
void swap_value(int a, int b) { int t = a; a = b; b = t; }
void swap_ref(int *a, int *b) { int t = *a; *a = *b; *b = t; }
int main(void) {
    int x = 1, y = 2;
    swap_value(x, y);  printf("after swap_value: x=%d y=%d\n", x, y);
    swap_ref(&x, &y);  printf("after swap_ref  : x=%d y=%d\n", x, y);
    return 0;
}
