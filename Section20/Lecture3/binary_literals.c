#include <stdio.h>

int main(void) {
    int flags = 0b1010'1100;
    int mask = 0b1111'0000;
    int permission = 0b101'101'101;

    printf("flags = %d (0x%X)\n", flags, flags);
    printf("mask = %d (0x%X)\n", mask, mask);
    printf("permission = %d (octal %o)\n", permission, permission);
    printf("flags & mask = 0x%X\n", flags & mask);
    return 0;
}
