#include <stdio.h>
#include "student.h"
#include "storage.h"
#include "input.h"

int main(void) {
    int choice;

    loadFromFile();

    do {
        printf("\n===== Student Record System =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Save Records\n");
        printf("7. Exit\n");

        if (!readInt("Enter your choice: ", &choice)) {
            printf("\nEnd of input.\n");
            return 0;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: saveToFile(); break;
            case 7: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}
