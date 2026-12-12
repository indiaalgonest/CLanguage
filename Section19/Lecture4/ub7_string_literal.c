#include <stdio.h>

int main(void) {
    char *str = "Hello";
    str[0] = 'h';                /* Undefined Behavior */
    printf("%s\n", str);
    return 0;
}
