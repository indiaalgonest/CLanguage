#include<stdio.h>
#define DATA_FILE "students.dat"

int main(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }
    fclose(fp);
    printf("File '%s' opened successfully.\n", DATA_FILE);
    return 0;
}