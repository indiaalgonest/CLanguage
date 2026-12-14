#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "contact.h"

static void showMenu(void) {
    printf("\n======= Contact Manager =======\n");
    printf("1. Add Contact\n");
    printf("2. Display All Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Load Contacts\n");
    printf("7. Exit\n");
    printf("Enter your choice: ");
}

int main(void) {
    char line[16];
    int choice;

    loadFromFile();
    if (count > 0) {
        printf("Loaded %d contact(s) from %s\n", count, DATA_FILE);
    }

    do {
        showMenu();
        if (!readLine(line, sizeof line)) {
            printf("\nEnd of input.\n");
            return 0;
        }
        choice = atoi(line);

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayContacts(); break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5: saveToFile(); break;
            case 6:
                loadFromFile();
                printf("Loaded %d contact(s).\n", count);
                break;
            case 7:
                if (hasUnsavedChanges()) {
                    char answer[8];
                    printf("You have unsaved changes. Save before exit? (y/n): ");
                    if (readLine(answer, sizeof answer) && tolower((unsigned char)answer[0]) == 'y') {
                        saveToFile();
                    }
                }
                printf("Goodbye!\n");
                break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}
