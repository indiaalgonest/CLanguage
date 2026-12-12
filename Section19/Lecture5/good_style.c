#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 5

/* Returns the average of count integers; count must be > 0. */
static float calculate_average(const int *values, int count)
{
    int sum = 0;

    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return (float)sum / count;
}

int main(void)
{
    int *scores = malloc(MAX_SIZE * sizeof(int));
    if (scores == NULL) {
        fprintf(stderr, "Out of memory\n");
        return 1;
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        scores[i] = (i + 1) * 10;
    }

    printf("%.1f\n", calculate_average(scores, MAX_SIZE));
    free(scores);
    return 0;
}
