#include <stdio.h>

int countLetters(const char *text) {
    int count = 0;
    while (text[count] != '\0') {
        count++;
    }
    return count;
}

int main(void) {
    const char *name = NULL;
    printf("Length: %d\n", countLetters(name));
    return 0;
}
