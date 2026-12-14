#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"

struct Contact contacts[MAX_CONTACTS];
int count = 0;
static int unsaved = 0;

int readLine(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        int ch;                                     /* line too long: discard the rest */
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    return 1;
}

/* ---------- small private helpers ---------- */
/* Reads a field and rejects input that would not fit in dest.
   Returns 1 on success, 0 at end of input, -1 if too long. */
static int readField(char *dest, size_t size, const char *label) {
    char tmp[256];
    if (!readLine(tmp, sizeof tmp)) return 0;
    if (strlen(tmp) >= size) {
        printf("%s is too long (maximum %zu characters)!\n", label, size - 1);
        return -1;
    }
    strcpy(dest, tmp);
    return 1;
}

static int isValidPhone(const char *p) {
    size_t i = 0;
    if (p[0] == '+') i = 1;
    if (p[i] == '\0') return 0;
    for (; p[i] != '\0'; i++) {
        if (!isdigit((unsigned char)p[i])) return 0;
    }
    return 1;
}

static int isValidEmail(const char *e) {
    const char *at = strchr(e, '@');
    return at != NULL && at != e && strchr(at, '.') != NULL && e[strlen(e) - 1] != '.';
}

static int containsIgnoreCase(const char *text, const char *part) {
    size_t n = strlen(part);
    if (n == 0) return 0;
    for (size_t i = 0; text[i] != '\0'; i++) {
        size_t j = 0;
        while (j < n && text[i + j] != '\0' &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)part[j])) {
            j++;
        }
        if (j == n) return 1;
    }
    return 0;
}

static int findByPhone(const char *phone) {
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].phone, phone) == 0) return i;
    }
    return -1;
}

static void printHeader(void) {
    printf("\n%-4s%-20s %-15s %s\n", "No.", "Name", "Phone", "Email");
}

static void printRow(int number, const struct Contact *c) {
    printf("%-4d%-20s %-15s %s\n", number, c->name, c->phone, c->email);
}

/* ---------- features ---------- */
void addContact(void) {
    if (count >= MAX_CONTACTS) {
        printf("Contact list is full!\n");
        return;
    }

    struct Contact c = {0};                         /* zero the unused bytes */

    printf("\nEnter Name: ");
    if (readField(c.name, sizeof c.name, "Name") <= 0) return;
    if (c.name[0] == '\0') {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter Phone: ");
    if (readField(c.phone, sizeof c.phone, "Phone") <= 0) return;
    if (!isValidPhone(c.phone)) {
        printf("Invalid phone number! Use digits only (a leading + is allowed).\n");
        return;
    }
    if (findByPhone(c.phone) != -1) {
        printf("A contact with this phone number already exists!\n");
        return;
    }

    printf("Enter Email: ");
    if (readField(c.email, sizeof c.email, "Email") <= 0) return;
    if (!isValidEmail(c.email)) {
        printf("Invalid email address!\n");
        return;
    }

    contacts[count++] = c;
    unsaved = 1;
    printf("Contact added successfully!\n");
}

void displayContacts(void) {
    if (count == 0) {
        printf("\nNo contacts found!\n");
        return;
    }

    printHeader();
    for (int i = 0; i < count; i++) {
        printRow(i + 1, &contacts[i]);
    }
    printf("\nTotal contacts: %d\n", count);
}

void searchContact(void) {
    if (count == 0) {
        printf("\nNo contacts available to search!\n");
        return;
    }

    char choice[8], term[50];
    printf("\nSearch by: 1. Name   2. Phone\nEnter choice: ");
    if (!readLine(choice, sizeof choice)) return;
    if (choice[0] != '1' && choice[0] != '2') {
        printf("Invalid choice!\n");
        return;
    }

    printf(choice[0] == '1' ? "Enter name (or part of it): " : "Enter phone (or part of it): ");
    if (!readLine(term, sizeof term)) return;

    int found = 0;
    for (int i = 0; i < count; i++) {
        const char *field = (choice[0] == '1') ? contacts[i].name : contacts[i].phone;
        if (containsIgnoreCase(field, term)) {
            if (found == 0) printHeader();
            printRow(i + 1, &contacts[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No matching contact found!\n");
    } else {
        printf("\nMatches found: %d\n", found);
    }
}

void deleteContact(void) {
    if (count == 0) {
        printf("\nNo contacts available to delete!\n");
        return;
    }

    char phone[PHONE_SIZE], answer[8];
    printf("\nEnter phone number of the contact to delete: ");
    if (!readLine(phone, sizeof phone)) return;

    int i = findByPhone(phone);
    if (i == -1) {
        printf("Contact not found!\n");
        return;
    }

    printf("Delete %s (%s)? (y/n): ", contacts[i].name, contacts[i].phone);
    if (!readLine(answer, sizeof answer)) return;
    if (tolower((unsigned char)answer[0]) != 'y') {
        printf("Delete cancelled.\n");
        return;
    }

    for (int j = i; j < count - 1; j++) {
        contacts[j] = contacts[j + 1];
    }
    count--;
    unsaved = 1;
    printf("Contact deleted successfully!\n");
}

void saveToFile(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(contacts, sizeof(struct Contact), (size_t)count, fp);
    fclose(fp);

    unsaved = 0;
    printf("Contacts saved successfully!\n");
}

void loadFromFile(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        return;                                     /* first run: no file yet */
    }

    int n = 0;
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX_CONTACTS ||
        fread(contacts, sizeof(struct Contact), (size_t)n, fp) != (size_t)n) {
        printf("Data file is damaged. Starting with no contacts.\n");
        count = 0;
    } else {
        count = n;
    }
    unsaved = 0;
    fclose(fp);
}

int hasUnsavedChanges(void) {
    return unsaved;
}
