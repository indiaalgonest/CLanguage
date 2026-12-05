/* Section 16, Lecture 1: What is Recursion?  (demo for slide 15)
 *
 * Compile:  gcc -Wall -Wextra -o recursion_demo lecture1_recursion_demo.c
 * Note:     gcc prints one warning for forever() (infinite recursion).
 *           That is expected: step 5 has no base case on purpose.
 * Run:      ./recursion_demo          (steps 1 to 4)
 *           ./recursion_demo crash    (step 5: no base case, WILL crash)
 */
#include <stdio.h>
#include <string.h>
/* Step 1: print 1 to N. The printf runs AFTER the recursive call. */
void printNumbers(int n) {
    if (n == 0) {               /* Base case */
        return;
    }
    printNumbers(n - 1);        /* Recursive case */
    printf("%d ", n);
}
void printReverse(int n) {
    if (n == 0) {
        return;
    }
    printf("%d ", n);
    printReverse(n - 1);
}
/* Step 3: the queue analogy. Person 1 is first in the queue. */
int peopleAhead(int position) {
    if (position == 1) {        /* First person: nobody ahead */
        return 0;
    }
    return 1 + peopleAhead(position - 1);
}
/* Step 4: indirect recursion. isEven calls isOdd, isOdd calls isEven. */
int isOdd(int n);               /* declaration, so isEven can call it */

int isEven(int n) {
    return n == 0 ? 1 : isOdd(n - 1);
}

int isOdd(int n) {
    return n == 0 ? 0 : isEven(n - 1);
}
/* Step 5: NO base case. Only called when you run with the word "crash". */
void forever(int n) {
    printf("%d\n", n);
    forever(n + 1);
}
int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "crash") == 0) {
        printf("Step 5: recursion with no base case\n");
        forever(1);             /* ends with a stack overflow */
        return 0;
    }
    printf("Step 1: print numbers 1 to 5\n");
    printNumbers(5);
    printf("\n\n");
    printf("\nStep 2: print numbers 5 to 1\n");
    printReverse(5);
    printf("\n\n");
    printf("\nStep 3: people ahead of position 3\n");
    printf("People ahead: %d\n", peopleAhead(3));
    printf("Step 4: check if numbers are even or odd\n");
    printf("Is 4 even? %s\n", isEven(4) ? "Yes" : "No");
    printf("Is 5 even? %s\n", isEven(5) ? "Yes" : "No");

    printf("Step 4: indirect recursion\n");
    printf("isEven(4) = %d\n", isEven(4));
    printf("isOdd(4)  = %d\n", isOdd(4));
    printf("isEven(7) = %d\n", isEven(7));
    printf("isOdd(7)  = %d\n", isOdd(7));
    printf("\nRun with the word crash to see step 5.\n");
    return 0;
}