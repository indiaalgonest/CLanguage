#include <stdio.h>
#include <stdlib.h>

[[noreturn]]
void fatal_error(const char *message) {
    fprintf(stderr, "fatal: %s\n", message);
    exit(1);
}

int check(int x) {
    if (x > 0) {
        return x;
    }
    fatal_error("x must be positive");
}

int main(void) {
    printf("%d\n", check(-1));
    return 0;
}
