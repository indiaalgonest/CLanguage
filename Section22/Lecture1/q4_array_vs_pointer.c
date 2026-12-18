#include <stdio.h>
void f(int a[]) { printf("inside function: sizeof(a) = %zu\n", sizeof a); }
int main(void) {
    int arr[5] = {1, 2, 3, 4, 5};
    int *p = arr;
    printf("sizeof(arr) = %zu\n", sizeof arr);
    printf("sizeof(p)   = %zu\n", sizeof p);
    printf("arr[2] = %d, p[2] = %d, *(arr+2) = %d\n", arr[2], p[2], *(arr + 2));
    p++;                           /* fine: a pointer can move */
    printf("after p++, *p = %d\n", *p);
    // /* arr++;  <- compile error: an array name is not modifiable */
    f(arr);
    return 0;
}
