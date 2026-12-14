#include <stdio.h>

/* Project 2 preview: the menu only. */
int main(void) {
    int choice;

    do {
        printf("\n=== Contact Manager ===\n");
        printf("1. Add contact\n");
        printf("2. View all contacts\n");
        printf("3. Search contact\n");
        printf("4. Delete contact\n");
        printf("5. Save contacts\n");
        printf("6. Load contacts\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            return 1;
        }
        if (choice >= 1 && choice <= 6) {
            printf("Option %d: coming in a later lecture\n", choice);
        } else if (choice != 0) {
            printf("Invalid choice\n");
        }
    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}
