#include <stdio.h>

const unsigned char logo[] = {
#embed "logo.bin"
};

int main(void) {
    printf("%zu bytes\n", sizeof(logo));
    return 0;
}
