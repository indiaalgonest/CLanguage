// appinfo.c
#include <stdio.h>
#include "appinfo.h"

int userCount = 0;                 // the one real definition

void printPerson(Person p) {
    printf("%s is %d years old\n", p.name, p.age);
}
