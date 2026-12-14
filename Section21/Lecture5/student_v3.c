#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants used throughout the program.
#define MAX 100
#define FILENAME "students.dat"

// A structure represents one complete student record.
struct Student {
    int roll;       // Unique roll number used to identify a student.
    char name[50];  // Student name stored as a null-terminated string.
    float marks;    // Student marks, expected to be from 0 to 100.
};

// An array stores all student records in memory.
struct Student students[MAX];
int count = 0; // Number of records currently stored in the array.

/* ---------- Input helper functions ---------- */

// Reads one complete input line and replaces the newline with '\0'.
static int readLine(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 0; // 0 means end of input or an input error.
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
    return 1; // 1 means the line was read successfully.
}

// Reads an integer safely and keeps asking until the input is valid.
static int readInt(const char *prompt, int *value) {
    char buffer[64];
    char extra;
    for(;;) {
        printf("%s", prompt);
        if (!readLine(buffer, sizeof(buffer))) {
            return 0;
        }
        // sscanf is valid only when exactly one integer is supplied.
        if (sscanf(buffer, "%d %c", value, &extra) == 1) {
            return 1;
        }
        printf("Invalid input. Please enter a valid Roll Number(only numbers).\n");
    }   
}

// Reads a floating-point number safely and keeps asking until valid.
static int readFloat(const char *prompt, float *value) {
    char buffer[64];
    char extra;
    for(;;) {
        printf("%s", prompt);
        if (!readLine(buffer, sizeof(buffer))) {
            return 0;
        }
        // Extra characters after the number make the input invalid.
        if (sscanf(buffer, "%f %c", value, &extra) == 1) {
            return 1;
        }
        printf("Invalid input. Please enter valid marks in floating-point format.\n");
    }   
}

// Searches the array for a roll number and returns its array index.
// Returns -1 when no matching student is present.
static int findIndex(int roll) {
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            return i;
        }
    }
    return -1;
}

/* ---------- Student management functions ---------- */

// Adds a new student if the array is not full and the roll number is unique.
void addStudent(void)
{
    if (count >= MAX) {
        printf("Cannot add more students. Maximum limit reached.\n");
        return;
    }
    int roll;
    float marks;
    char name[50];
    if(!readInt("\nEnter roll number: ", &roll)) 
        return; // Stop without adding if input cannot be read.
    if(findIndex(roll) != -1) {
        printf("Student with roll number %d already exists.\n", roll);
        return;
    }   
    printf("Enter name: ");
    if(!readLine(name, sizeof(name))) return;
    if(name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    // Repeat until marks are within the valid range.
    for(;;) {
        printf("Enter marks: ");
        if (!readFloat("Enter marks: ", &marks)) return;
        if(marks < 0 || marks > 100) {
            printf("Marks must be between 0 and 100. in floating-point format.\n");
        } else {
            break;
        }
    }   
    // Store values at the next available array position.
    students[count].roll = roll;
    strcpy(students[count].name, name);
    students[count].marks = marks;
    count++;
    printf("Student added successfully.\n");
}

// Prints every stored student in a table-like format.
void displayAllStudents(void)
{
    if (count == 0) {
        printf("No students to display.\n");
        return;
    }
    printf("\n%-8s%-20s %s\n", "Roll No", "Name", "Marks");
    // Loop through only the used part of the students array.
    for (int i = 0; i < count; i++) {
        printf("%-8d%-20s %.2f\n", students[i].roll, students[i].name, students[i].marks);
    }
    printf("\nTotal students: %d\n", count);
}

// Finds a student using the roll number and prints the matching record.
void searchStudent(void)
{
    if (count == 0) {
        printf("No students to search.\n");
        return;
    }
    int roll;
    if(!readInt("\nEnter roll number to search: ", &roll)) {
        return;
    }
    int i = findIndex(roll);
    if(i != -1) {
        printf("\nStudent found:\n");
        printf("Roll No :    %d\n", students[i].roll);
        printf("Name    :    %s\n", students[i].name);
        printf("Marks   :    %.2f\n", students[i].marks);
    }
    else {
        printf("Student with roll number %d not found.\n", roll);
    }
}

// Deletes a matching student after the user confirms the operation.
void deleteStudent(void)
{
    if (count == 0) {
        printf("No students to delete.\n");
        return;
    }
    int roll;
    if(!readInt("\nEnter roll number to delete: ", &roll)) {
        return;
    }
    int i = findIndex(roll);
    if(i == -1) {
        printf("Student with roll number %d not found.\n", roll);
        return;
    }
    char confirm[4];
    printf("Are you sure you want to delete student with roll number %d? (y/n): ", roll);
    if(!readLine(confirm, sizeof(confirm))) return;
    if (strcmp(confirm, "y") == 0 || strcmp(confirm, "Y") == 0) {
        // Move each record after i one position left to close the gap.
        for (int j = i; j < count - 1; j++) {
            students[j] = students[j + 1];
        }
        count--;
        printf("Student with roll number %d deleted successfully.\n", roll);
    } else {
        printf("Delete operation cancelled.\n");
    }
}

// Updates the name and marks of a student identified by roll number.
void updateStudent(void)
{
    if (count == 0) {
        printf("No students to update.\n");
        return;
    }
    int roll;
    if(!readInt("\nEnter roll number to update: ", &roll)) {
        return;
    }
    int i = findIndex(roll);
    if(i == -1) {
        printf("Student with roll number %d not found.\n", roll);
        return;
    }
    char name[50];
    float marks;
    printf("Enter new name: ");
    if(!readLine(name, sizeof(name))) return;
    if(name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    // Repeat until the replacement marks are valid.
    for(;;) {
        printf("Enter new marks: ");
        if (!readFloat("Enter new marks: ", &marks)) return;
        if(marks < 0 || marks > 100) {
            printf("Marks must be between 0 and 100. in floating-point format.\n");
        } else {
            break;
        }
    }   
    // Preserve the roll number while replacing the editable fields.
    strcpy(students[i].name, name);
    students[i].marks = marks;
    printf("Student with roll number %d updated successfully.\n", roll);
}

/* ---------- File handling functions ---------- */

// Saves the current student count and records in binary format.
void saveToFile(void)
{
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    // First save count so loadFromFile knows how many records to read.
    fwrite(&count, sizeof(int), 1, file);
    // Save exactly count Student structures, not the unused array positions.
    fwrite(students, sizeof(struct Student), count, file);
    fclose(file);
    printf("Students saved to file successfully.\n");
}

// Loads saved records from the binary file when the program starts.
void loadFromFile(void)
{
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        printf("No existing data found. Starting fresh.\n");
        return;
    }
    int n=0;
    if(fread(&n, sizeof(int), 1, file) != 1 || n < 0 || n > MAX || fread(students, sizeof(struct Student), (size_t)n, file) != (size_t)n) {
        printf("Data file Damaged.Error reading student data from file.\n");
        count = 0; // Discard damaged data and start with an empty list.
    } else {
        count = n;
    }
    fclose(file); 
}

// Program entry point: loads data, shows the menu, and runs until Exit.
int main(void) {
    int choice;
    loadFromFile(); // Restore previously saved records before showing the menu.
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
        // scanf reads only the menu number; the switch sends it to the matching function.
        if(scanf("%d", &choice) != 1) {
            return 1; // Stop when menu input is not a number.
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