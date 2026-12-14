#include<stdio.h>
#define DATA_FILE "students.dat"
#define MAX_STUDENTS 100
struct Student {
    int roll;
    char name[50];
    float marks;
};
struct Student students[MAX_STUDENTS];
int count = 0;
void showMenu(void);
void addStudent(void);
void displayAllStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
void saveToFile(void);
void loadFromFile(void);
void showMenu(void) {
    printf("\n=======Student Management System=======\n");
    printf("1. Add Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Save to File\n");
    printf("7. Exit\n");
    printf("Enter your choice: ");
}
/* Stubs: each one is implemented in a later lecture */
void addStudent(void)         { printf("[stub] addStudent\n"); }
void displayAllStudents(void) { printf("[stub] displayAllStudents\n"); }
void searchStudent(void)      { printf("[stub] searchStudent\n"); }
void updateStudent(void)      { printf("[stub] updateStudent\n"); }
void deleteStudent(void)      { printf("[stub] deleteStudent\n"); }
void saveToFile(void)         { printf("[stub] saveToFile\n"); }
void loadFromFile(void)       { printf("[stub] loadFromFile\n"); }

int main(void) {
    int choice;
    loadFromFile();
    do {
        showMenu();
        if(scanf("%d", &choice) != 1) {
            return 1; // Exit if input is not a number
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: saveToFile(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    return 0;
}