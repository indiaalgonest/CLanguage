/* Section 15, Lecture 3 - demo: Binary Files
   Steps: 1 Create an array of 3 students   2 Write it with fwrite ("wb")
          3 Read it back with fread ("rb") into a second array
          4 Display the second array   5 Look at students.dat in the editor
   Compile: gcc -Wall -Wextra lecture3_binary_files_demo.c -o demo
   Run:     ./demo   (students.dat is created in the folder you run it from) */
#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    /* ===== Step 1: create the array ===== */
    struct Student s[3] = {
        {101, "Rahul", 89.5},
        {102, "Priya", 92.0},
        {103, "Amit",  78.5}
    };
    struct Student t[3];                /* empty array to read into */
    size_t count;

    /* ===== Step 2: write the whole array with ONE fwrite ===== */
    FILE *fp = fopen("students.dat", "wb");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    count = fwrite(s, sizeof(struct Student), 3, fp);   /* no & : array name is an address */
    fclose(fp);
    printf("Written %zu records (each %zu bytes)\n", count, sizeof(struct Student));

    /* ===== Step 3: read the whole array with ONE fread ===== */
    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    count = fread(t, sizeof(struct Student), 3, fp);
    fclose(fp);
    printf("Read %zu records\n\n", count);

    /* ===== Step 4: display the second array ===== */
    for (int i = 0; i < 3; i++) {
        printf("%d %s %.1f\n", t[i].roll, t[i].name, t[i].marks);
    }

    /* ===== Step 5: now open students.dat in VS Code: it is not readable text.
       Its size on disk is 3 x sizeof(struct Student). ===== */
    printf("\nOpen students.dat in the editor: it is a binary file.\n");

    return 0;
}