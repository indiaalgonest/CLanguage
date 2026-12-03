//Project Text Students Record
#include <stdio.h>

#define FILE_NAME "students.txt"

struct Student {
    char name[50];
    int roll;
    float marks;
};
void addStudent(void) {
    struct Student s;

    printf("Enter StudentName  : ");
    if (scanf(" %49[^\n]", s.name) != 1) return;
    printf("Enter student Roll  : ");
    if (scanf("%d", &s.roll) != 1) return;
    printf("Enter student Marks : ");
    if (scanf("%f", &s.marks) != 1) return;

    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(fp, "%s,%d,%.1f\n", s.name, s.roll, s.marks);
    fclose(fp);
    printf("Record saved in the file.\n");
}
void displayStudents(void) {
    struct Student s;
    int count = 0;

    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("No records yet.\n");
        return;
    }

    printf("\n%-20s %-6s %s\n", "Name", "Roll", "Marks");
    printf("---------------------------------------\n");
    while (fscanf(fp, " %49[^,],%d,%f", s.name, &s.roll, &s.marks) == 3) {
        printf("%-20s %-6d %.1f\n", s.name, s.roll, s.marks);
        count++;
    }
    fclose(fp);
    printf("Total records: %d\n", count);
}
int main() {
    int choice;

    do {
        printf("\n===== Student Record System (Text File) =====\n");
        printf("1. Add student\n2. Display all students\n3. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1: addStudent();      break;
            case 2: displayStudents(); break;
            case 3: printf("Goodbye!\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 3);

    return 0;
}