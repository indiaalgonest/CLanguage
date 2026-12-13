#include <stdio.h>
#include <stdlib.h>

__attribute__((deprecated))
void old_function(void) { printf("old\n"); }

__attribute__((noreturn))
void quit(void) { exit(0); }

int main(void) {
    __attribute__((unused)) int not_used = 5;
    old_function();
    quit();
}
