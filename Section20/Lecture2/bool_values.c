#include <stdio.h>
#include <stdbool.h>

int main(void) {
    bool b = 5;                  /* any non-zero becomes 1 */
    bool z = 0;
    printf("b = %d, z = %d\n", b, z);
    printf("sizeof(bool) = %zu\n", sizeof(bool));
    printf("sizeof(true) = %zu\n", sizeof(true));
    return 0;
}
