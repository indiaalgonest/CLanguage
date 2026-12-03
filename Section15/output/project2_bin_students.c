//Project Text Students Record
#include <stdio.h>

#define FILE_NAME "studentss.dat"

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

    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    if(fwrite(&s, sizeof(struct Student), 1, fp)!= 1) {
        printf("Error writing to file!\n");
    }else {
        printf("Record saved in the file.\n");
    }
    fclose(fp);
    
}
void displayStudents(void) {
    struct Student s;
    int count = 0;

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records yet.\n");
        return;
    }

    printf("\n%-20s %-6s %s\n", "Name", "Roll", "Marks");
    printf("---------------------------------------\n");
    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        printf("%-20s %-6d %.1f\n", s.name, s.roll, s.marks);
        count++;
    }
    fclose(fp);
    printf("Total records: %d\n", count);
}
void searchStudent(void) {
    struct Student s;
    int roll, found = 0;

    printf("Enter roll number to search: ");
    if (scanf("%d", &roll) != 1) return;

    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records yet.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long total = ftell(fp) / (long)sizeof(struct Student);

    for (long i = 0; i < total; i++) {
        fseek(fp, i * (long)sizeof(struct Student), SEEK_SET);
        if (fread(&s, sizeof(struct Student), 1, fp) != 1) break;
        if (s.roll == roll) {
            printf("Found at record %ld: %d %s %.1f\n", i + 1, s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Student with roll %d not found.\n", roll);
    }
    fclose(fp);
}
int main() {
    int choice;

    do {
        printf("\n===== Student Record System (Text File) =====\n");
        printf("1. Add student\n2. Display all students\n3. Search student\n4. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1: addStudent();      break;
            case 2: displayStudents(); break;
            case 3: searchStudent();   break;
            case 4: printf("Goodbye!\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}