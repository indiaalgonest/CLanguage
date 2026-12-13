#include <stdio.h>

int main(void) {
    long population_old = 1400000000;
    long population_new = 1'400'000'000;
    int file_size_old = 1048576;
    int file_size_new = 1'048'576;
    int binary_like = 0b1111'0000'1111;

    printf("%ld %ld\n", population_old, population_new);
    printf("%d %d\n", file_size_old, file_size_new);
    printf("%d\n", binary_like);
    printf("same? %d %d\n", population_old == population_new, file_size_old == file_size_new);
    return 0;
}
