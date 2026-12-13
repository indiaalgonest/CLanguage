#include <stdio.h>

enum Status : int {
    Success = 0,
    Error = -1
};

enum Small : unsigned char { A = 1, B = 200 };

int main(void) {
    enum Status s = Error;
    printf("%d %zu %zu\n", s, sizeof(enum Status), sizeof(enum Small));
    return 0;
}
