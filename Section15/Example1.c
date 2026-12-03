/* Section 15, Lecture 1 - demo: Introduction to File Handling
   Steps: 1 Include and FILE *fp   2 Write (open "w", check NULL, fprintf, fclose)
          3 See the file (open student.txt in the editor)
          4 Read back (open "r", fscanf, fclose, print)
          5 Missing file (show the NULL check)
   Compile: gcc -Wall -Wextra lecture1_file_intro_demo.c -o demo
   Run:     ./demo   (student.txt is created in the folder you run it from) */
#include <stdio.h>                      /* Step 1: FILE and fopen live here */

int main() {
    FILE *fp;                           /* Step 1: the file pointer */
    char name[50];
    int marks;

    /* ===== Step 2: write ===== */
    // fp = fopen("student.txt", "w");     /* "w" = create / overwrite for writing */
    if (fp == NULL) {
        printf("Cannot open file for writing\n");
        return 1;
    }
    // fprintf(fp, "Rahul 85\n");          /* like printf, but into the file */
    fclose(fp);                         /* always close */
    printf("Saved to file.\n");

    /* ===== Step 3: pause here and open student.txt in VS Code ===== */
    /* It contains:  Rahul 85   (9 bytes with the newline) */

    /* ===== Step 4: read back ===== */
    fp = fopen("student.txt", "r");     /* "r" = open for reading */
    if (fp == NULL) {
        printf("Cannot open file for reading\n");
        return 1;
    }
    fscanf(fp, "%s %d", name, &marks);  /* like scanf, but from the file */
    fclose(fp);
    printf("Read back: %s %d\n", name, marks);

    /* ===== Step 5: a file that does not exist ===== */
    fp = fopen("missing.txt", "r");
    if (fp == NULL) {
        printf("missing.txt not found, fopen returned NULL\n");
    } else {
        fclose(fp);
    }

    return 0;
}