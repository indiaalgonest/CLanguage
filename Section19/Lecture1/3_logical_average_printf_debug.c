#include <stdio.h>

int main(void) {
    int a = 80, b = 90, c = 70;
    int average = a + b + c / 3;
    printf("DEBUG: c / 3 = %d\n", c / 3);       /* print debugging */
    printf("DEBUG: a + b + c / 3 = %d\n", average);
    printf("Average: %d\n", average);
    return 0;
}
