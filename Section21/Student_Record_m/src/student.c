#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "student.h"
#include "input.h"

struct Student students[MAX];
int count = 0;

static int findIndex(int roll) {
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) return i;
    }
    return -1;
}

/* ---------- features ---------- */
void addStudent(void) {
    if (count >= MAX) {
        printf("Record limit reached!\n");
        return;
    }

    int roll;
    float marks;
    char name[50];

    if (!readInt("\nEnter Roll Number: ", &roll)) return;
    if (findIndex(roll) != -1) {                    /* improvement 1: no duplicates */
        printf("Roll %d already exists!\n", roll);
        return;
    }

    printf("Enter Name: ");
    if (!readLine(name, sizeof name)) return;
    if (name[0] == '\0') {                          /* extra: name must not be empty */
        printf("Name cannot be empty!\n");
        return;
    }

    for (;;) {                                      /* extra: marks between 0 and 100 */
        if (!readFloat("Enter Marks (0-100): ", &marks)) return;
        if (marks >= 0 && marks <= 100) break;
        printf("Marks must be between 0 and 100.\n");
    }

    students[count].roll = roll;
    strcpy(students[count].name, name);
    students[count].marks = marks;
    count++;
    printf("Student added successfully!\n");
}

void displayAllStudents(void) {
    if (count == 0) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n%-8s%-20s %s\n", "Roll", "Name", "Marks");   /* improvement 2: table */
    for (int i = 0; i < count; i++) {
        printf("%-8d%-20s %.2f\n", students[i].roll, students[i].name, students[i].marks);
    }
    printf("\nTotal students: %d\n", count);                /* improvement 6: count */
}

void searchStudent(void) {
    if (count == 0) {
        printf("\nNo records available to search!\n");
        return;
    }

    int roll;
    if (!readInt("\nEnter Roll Number to search: ", &roll)) return;

    int i = findIndex(roll);
    if (i == -1) {
        printf("Student with Roll %d not found!\n", roll);
        return;
    }
    printf("\nStudent Found!\n");
    printf("Roll  : %d\n", students[i].roll);
    printf("Name  : %s\n", students[i].name);
    printf("Marks : %.2f\n", students[i].marks);
}

void updateStudent(void) {
    if (count == 0) {
        printf("\nNo records available to update!\n");
        return;
    }

    int roll;
    if (!readInt("\nEnter Roll Number to update: ", &roll)) return;

    int i = findIndex(roll);
    if (i == -1) {
        printf("Student with Roll %d not found!\n", roll);
        return;
    }

    char name[50];
    float marks;
    printf("Enter New Name: ");
    if (!readLine(name, sizeof name)) return;
    if (name[0] == '\0') {
        printf("Name cannot be empty!\n");
        return;
    }
    for (;;) {
        if (!readFloat("Enter New Marks (0-100): ", &marks)) return;
        if (marks >= 0 && marks <= 100) break;
        printf("Marks must be between 0 and 100.\n");
    }
    strcpy(students[i].name, name);
    students[i].marks = marks;
    printf("Student updated successfully!\n");
}

void deleteStudent(void) {
    if (count == 0) {
        printf("\nNo records available to delete!\n");
        return;
    }

    int roll;
    if (!readInt("\nEnter Roll Number to delete: ", &roll)) return;

    int i = findIndex(roll);
    if (i == -1) {
        printf("Student with Roll %d not found!\n", roll);
        return;
    }

    char answer[16];                                /* improvement 5: confirmation */
    printf("Delete %s (Roll %d)? (y/n): ", students[i].name, students[i].roll);
    if (!readLine(answer, sizeof answer)) return;
    if (tolower((unsigned char)answer[0]) != 'y') {
        printf("Delete cancelled.\n");
        return;
    }

    for (int j = i; j < count - 1; j++) {
        students[j] = students[j + 1];
    }
    count--;
    printf("Student deleted successfully!\n");
}
