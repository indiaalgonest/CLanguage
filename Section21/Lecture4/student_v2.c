#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILENAME "students.dat"
struct Student {
    int roll;
    char name[50];
    float marks;
};
struct Student students[MAX];
int count = 0;
void addStudent(void)
{
    if (count >= MAX) {
        printf("Cannot add more students. Maximum limit reached.\n");
        return;
    }
    printf("\nEnter roll number: ");
    scanf("%d", &students[count].roll);
    printf("Enter name: ");
    scanf(" %[^\n]", students[count].name);
    printf("Enter marks: ");
    scanf("%f", &students[count].marks);
    count++;
    printf("Student added successfully.\n");
}
void displayAllStudents(void)
{
    if (count == 0) {
        printf("No students to display.\n");
        return;
    }
    printf("\n------List of Students:--------\n");
    for (int i = 0; i < count; i++) {
        printf("Roll No :    %d\n", students[i].roll);
        printf("Name    :    %s\n", students[i].name);
        printf("Marks   :    %.2f\n", students[i].marks);
    }
}
void searchStudent(void)
{
    if (count == 0) {
        printf("No students to search.\n");
        return;
    }
    int roll, found = 0;
    printf("\nEnter roll number to search: ");
    scanf("%d", &roll);
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("\nStudent found:\n");
            printf("Roll No :    %d\n", students[i].roll);
            printf("Name    :    %s\n", students[i].name);
            printf("Marks   :    %.2f\n", students[i].marks);
            found = 1;
            break;
        }
    }
    if(!found)
    {
        printf("Student with roll number %d not found.\n", roll);
    }
}
void deleteStudent(void)
{
    if (count == 0) {
        printf("No students to delete.\n");
        return;
    }
    int roll, found = 0;
    printf("\nEnter roll number to delete: ");
    scanf("%d", &roll);
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            for (int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }
            count--;
            printf("Student with roll number %d deleted successfully.\n", roll);
            found = 1;
            break;
        }
    }
    if(!found)
    {
        printf("Student with roll number %d not found.\n", roll);
    }
}
void updateStudent(void)
{
    if (count == 0) {
        printf("No students to update.\n");
        return;
    }
    int roll, found = 0;
    printf("\nEnter roll number to update: ");
    scanf("%d", &roll);
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("Enter new name: ");
            scanf(" %[^\n]", students[i].name);
            printf("Enter new marks: ");
            scanf("%f", &students[i].marks);
            printf("Student with roll number %d updated successfully.\n", roll);
            found = 1;
            break;
        }
    }
    if(!found)
    {
        printf("Student with roll number %d not found.\n", roll);
    }
}
void saveToFile(void)
{
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, file);
    fwrite(students, sizeof(struct Student), count, file);
    fclose(file);
    printf("Students saved to file successfully.\n");
}
void loadFromFile(void)
{
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        printf("No existing data found. Starting fresh.\n");
        return;
    }
    fread(&count, sizeof(int), 1, file); //save the count of students first
    fread(students, sizeof(struct Student), count, file);
    fclose(file); 
}
int main(void) {
    int choice;
    loadFromFile(); // Load students from file at the start
    do {
        printf("\n=======Student Management System=======\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Update Student\n");
        printf("6. Save to File\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1) {
            return 1; // Exit if input is not a number
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: saveToFile(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    return 0;
}