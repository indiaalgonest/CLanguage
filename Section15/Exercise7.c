/* Exercise 7: File Size using File Positioning
   Works for any file, text or binary.
   Compile: gcc -Wall -Wextra exercise7_file_size.c -o ex7 */
#include <stdio.h>

int main() {
    char filename[100];

    printf("Enter file name: ");
    scanf("%99s", filename);

    FILE *fp = fopen(filename, "rb");       /* "rb" so the size is exact on every system */
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    fseek(fp, 0, SEEK_END);                 /* jump to the end */
    long size = ftell(fp);                  /* position at the end = size in bytes */
    fclose(fp);

    printf("File size: %ld bytes\n", size);
    return 0;
}