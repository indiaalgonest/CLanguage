/* Section 14, Lecture 6 -  demo: Enums
   Steps: 1 Weekday  2 Print values  3 Custom values (Status, Month)
          4 Menu program with enum case labels  5 Compare with and without enum
   Compile: gcc -Wall -Wextra lecture6_enum_demo.c -o demo
   Run:     ./demo   (type 1-4 when asked for a menu choice) */
#include <stdio.h>

/* Step 1: names start at 0 and count up automatically */
enum Weekday { Sunday, Monday, Tuesday, Wednesday, Thursday, Friday, Saturday };

/* Step 3: custom values, negatives allowed */
enum Status { Success = 1, Error = -1, Pending = 0 };

/* Step 3: first value set, the rest continue from it */
enum Month { Jan = 1, Feb, Mar, Apr, May, Jun, Jul, Aug, Sep, Oct, Nov, Dec };

/* Step 4: menu options */
enum Option { ADD = 1, SUBTRACT, MULTIPLY, EXIT };

int main() {
    /* ===== Steps 1 and 2: Weekday ===== */
    enum Weekday today;
    today = Wednesday;

    if (today == Wednesday) {
        printf("It's Wednesday!\n");
    }
    printf("Value of Wednesday: %d\n", Wednesday);
    printf("Value of Sunday   : %d\n", Sunday);

    /* ===== Step 3: custom values ===== */
    printf("\nStatus: Success = %d, Error = %d, Pending = %d\n",
           Success, Error, Pending);
    printf("Month : Jan = %d, Mar = %d, Dec = %d\n", Jan, Mar, Dec);

    /* ===== Step 4: menu program using enum names as case labels ===== */
    int a = 12, b = 4, choice;

    printf("\n1. Add\n2. Subtract\n3. Multiply\n4. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case ADD:      printf("Result: %d\n", a + b); break;
        case SUBTRACT: printf("Result: %d\n", a - b); break;
        case MULTIPLY: printf("Result: %d\n", a * b); break;
        case EXIT:     printf("Goodbye!\n");          break;
        default:       printf("Invalid choice\n");
    }

    /* ===== Step 5: same check with and without enum ===== */
    int day = 3;                           /* what does 3 mean? */
    if (day == 3) printf("\nWithout enum: day == 3 (magic number)\n");
    if (today == Wednesday) printf("With enum   : today == Wednesday (clear)\n");

    return 0;
}