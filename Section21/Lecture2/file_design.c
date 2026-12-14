#include<stdio.h>
#define DATA_FILE "students.dat"
struct Student {
    int roll;
    char name[50];
    float marks;
};
int main(void) {
    struct Student out[3] = {
        {1, "Alice", 85.5},
        {2, "Bob", 90.0},
        {3, "Charlie", 78.0}
    };
    struct Student in[3];
    int count=3 , loaded=0;
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return 1;
    }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(out, sizeof(struct Student), count, fp);
    fclose(fp);
    fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        perror("Error opening file for reading");
        return 1;
    }
    fread(&loaded, sizeof(int), 1, fp);
    size_t got=fread(in, sizeof(struct Student), count, fp);
    fclose(fp);
    printf("saved %d, loaded %d, read back %zu records\n", count, loaded, got);
    printf("last record: %d %s %.2f\n", in[2].roll, in[2].name, in[2].marks);
    return 0;
}