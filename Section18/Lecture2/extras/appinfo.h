// appinfo.h
#ifndef APPINFO_H
#define APPINFO_H

#define MAX_USERS 100              // macro

enum Level { LOW, MEDIUM, HIGH };  // enum

typedef struct {                   // typedef + struct
    char name[20];
    int age;
} Person;

extern int userCount;              // global declaration

void printPerson(Person p);        // function prototype

#endif
