#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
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
int main(void) {
    int choice;
    do {
        printf("\n=======Student Management System=======\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1) {
            return 1; // Exit if input is not a number
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
    return 0;
}