#include <stdio.h>
#include "student.h"
#include "storage.h"

void saveToFile(void) {
    FILE *fp = fopen(DATA_FILE, "wb");

    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(students, sizeof(struct Student), (size_t)count, fp);

    fclose(fp);
    printf("Records saved successfully!\n");
}

void loadFromFile(void) {
    FILE *fp = fopen(DATA_FILE, "rb");

    if (fp == NULL) {
        return;                                     /* first run */
    }

    int n = 0;
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX ||
        fread(students, sizeof(struct Student), (size_t)n, fp) != (size_t)n) {
        printf("Data file is damaged. Starting with no records.\n");   /* extra */
        count = 0;
    } else {
        count = n;
    }

    fclose(fp);
}
