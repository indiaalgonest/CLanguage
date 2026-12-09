// main.c
#include <stdio.h>
#include "appinfo.h"

int main(void) {
    Person p = {"Asha", 21};
    enum Level l = HIGH;
    userCount++;
    printPerson(p);
    printf("Users: %d of %d, level %d\n", userCount, MAX_USERS, l);
    return 0;
}
