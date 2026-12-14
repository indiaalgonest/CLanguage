#ifndef CONTACT_H
#define CONTACT_H

#include <stddef.h>

#define MAX_CONTACTS 100
#define NAME_SIZE    50
#define PHONE_SIZE   15
#define EMAIL_SIZE   50
#define DATA_FILE    "contacts.dat"

struct Contact {
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
    char email[EMAIL_SIZE];
};

/* Shared data: defined in contact.c */
extern struct Contact contacts[MAX_CONTACTS];
extern int count;

void addContact(void);
void displayContacts(void);
void searchContact(void);
void deleteContact(void);
void saveToFile(void);
void loadFromFile(void);

/* 1 if there are changes that were not saved yet */
int hasUnsavedChanges(void);

/* Reads one line of input. Returns 1 on success, 0 at end of input. */
int readLine(char *buf, size_t size);

#endif
