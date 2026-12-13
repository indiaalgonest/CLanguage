#include <stdio.h>

void with_attr([[maybe_unused]] int debug_mode) {
    printf("with attribute\n");
}

void without_attr(int debug_mode) {
    printf("without attribute\n");
}

int main(void) {
    with_attr(1);
    without_attr(1);
    return 0;
}
