#include <stdio.h>

int main(void) {
    double d = 0x1.2p3;
    unsigned int color = 0xFF'FF'FF;
    long big_number = 9'223'372'036'854'775'807;
    double money = 1'234.567'8;

    printf("d = %f\n", d);
    printf("color = 0x%X (%u)\n", color, color);
    printf("big_number = %ld\n", big_number);
    printf("money = %f\n", money);
    return 0;
}
