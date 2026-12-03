/* Section 15, Lecture 2 -  demo: Opening, Reading & Writing Text Files
   Steps: 1 Write ("w")   2 Show student.txt in the editor   3 Read back ("r")
          4 Append a second student ("a")   5 Missing file (error message)
   Compile: gcc -Wall -Wextra lecture2_text_files_demo.c -o demo
   Run:     ./demo   (student.txt is created in the folder you run it from) */
#include <stdio.h>

int main() {
    FILE *fp;
    char name[50];
    int roll;
    float marks;

    /* ===== Step 1: write one student ("w" creates or overwrites) ===== */
    fp = fopen("student.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fprintf(fp, "Rahul 101 89.5\n");
    fclose(fp);
    printf("Step 1: written\n");

    /* ===== Step 2: pause here and open student.txt in VS Code ===== */
    /* It contains:  Rahul 101 89.5 */

    /* ===== Step 3: read it back ("r") ===== */
    fp = fopen("student.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fscanf(fp, "%s %d %f", name, &roll, &marks);
    printf("Step 3: %s %d %.1f\n", name, roll, marks);
    fclose(fp);

    /* ===== Step 4: append a second student ("a" keeps old data) ===== */
    fp = fopen("student.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fprintf(fp, "Priya 102 92.5\n");
    fclose(fp);

    fp = fopen("student.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    printf("Step 4: file now holds\n");
    while (fscanf(fp, "%s %d %f", name, &roll, &marks) == 3) {  /* 3 = all fields read */
        printf("  %s %d %.1f\n", name, roll, marks);
    }
    fclose(fp);

    /* ===== Step 5: a file that does not exist ===== */
    fp = fopen("missing.txt", "r");
    if (fp == NULL) {
        printf("Step 5: Error opening file!\n");
    } else {
        fclose(fp);
    }

    return 0;
}