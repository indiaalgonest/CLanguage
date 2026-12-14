/* Project 1 preview: the menu only. Features are added in later lectures. */
#include <stdio.h>
int main(void) {
    int choice;
    do
    {
        printf("\n=== Student Record Management System ===\n");
        printf("1. Add new student\n");
        printf("2. Display all students\n");
        printf("3. Search student by roll number\n");
        printf("4. Update student details\n");
        printf("5. Delete student\n");
        printf("6. Save records to file\n");
        printf("7. Load records from file\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }
        if(choice >=1 && choice <= 7) {
            printf("Feature %d is not implemented yet.\n", choice);
        } else if(choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    printf("Goodbye!\n");
    return 0;
}