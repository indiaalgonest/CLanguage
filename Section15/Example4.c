/* Section 15, Lecture 4 - demo: File Positioning & Error Handling
   Steps: 1 Write A to Z (check fopen)   2 File size (fseek to the end, then ftell)
          3 Move and read (fseek to byte 20, back 10, rewind)
          4 Check every step (NULL checks)   5 Force an error (missing file)
   Compile: gcc -Wall -Wextra lecture4_positioning_errors_demo.c -o demo
   Run:     ./demo   (alpha.txt is created in the folder you run it from) */
#include <stdio.h>
#include <stdlib.h>                     /* exit() lives here */

int main() {
    FILE *fp;
    long size, pos;
    int ch;

    /* ===== Steps 1 and 4: write A to Z, checking fopen and fputs ===== */
    fp = fopen("alpha.txt", "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    if (fputs("ABCDEFGHIJKLMNOPQRSTUVWXYZ\n", fp) == EOF) {
        printf("Write failed!\n");
    }
    fclose(fp);
    printf("Data written.\n");

    fp = fopen("alpha.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    /* ===== Step 2: file size = position of the end ===== */
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    printf("File size: %ld bytes\n", size);          /* 26 letters + newline = 27 */

    /* ===== Step 3: move the pointer and read specific data ===== */
    fseek(fp, 20, SEEK_SET);                         /* 20 bytes from the start */
    ch = fgetc(fp);
    pos = ftell(fp);
    printf("Byte 20 is %c, position now %ld\n", ch, pos);

    fseek(fp, -10, SEEK_CUR);                        /* 10 bytes backward */
    pos = ftell(fp);
    ch = fgetc(fp);
    printf("10 bytes back: position %ld, char %c\n", pos, ch);

    rewind(fp);                                      /* back to the beginning */
    ch = fgetc(fp);
    printf("After rewind: first char %c\n", ch);

    /* extra: feof and ferror after a normal read of the whole file */
    rewind(fp);
    while ((ch = fgetc(fp)) != EOF) { }
    if (feof(fp))   printf("End of file reached\n");
    if (ferror(fp)) printf("Error occurred while reading\n");
    fclose(fp);

    /* ===== Step 5: intentionally open a file that does not exist ===== */
    fp = fopen("missing.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");             /* handled, no crash */
    } else {
        fclose(fp);
    }

    return 0;
}
