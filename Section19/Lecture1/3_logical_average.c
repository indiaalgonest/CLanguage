#include <stdio.h>

int main(void) {
    int a = 80, b = 90, c = 70;
    int average = a + b + c / 3;      /* bug: missing parentheses */
    printf("Average: %d\n", average);
    return 0;
}
