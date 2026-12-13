#include <stdio.h>

int main(void) {
    int one_million = 1'000'000;
    int flags = 0b1101'0011;

    printf("One Million: %d\n", one_million);
    printf("Flags in decimal: %d\n", flags);
    printf("Flags in hex: 0x%X\n", flags);

    return 0;
}
