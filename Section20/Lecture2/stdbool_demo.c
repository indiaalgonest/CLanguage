#include <stdio.h>
#include <stdbool.h>

bool is_even(int num) {
    return num % 2 == 0;
}

int main(void) {
    int number = 10;

    if (is_even(number)) {
        printf("%d is even\n", number);
    } else {
        printf("%d is odd\n", number);
    }

    bool is_logged_in = true;
    bool is_admin = false;

    if (is_logged_in && is_admin) {
        printf("Welcome Admin!\n");
    }
    printf("is_logged_in=%d is_admin=%d\n", is_logged_in, is_admin);
    return 0;
}
