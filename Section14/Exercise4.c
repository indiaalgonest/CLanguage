/* Exercise 4: Exercise 1 rewritten with typedef
   Compile: gcc -Wall -Wextra exercise4_typedef.c -o ex4 */
#include <stdio.h>

typedef struct {
    char title[100];
    char author[50];
    float price;
} Book;

int main() {
    Book b1;                      /* no 'struct' keyword needed */

    printf("Enter title: ");
    scanf(" %[^\n]", b1.title);

    printf("Enter author: ");
    scanf(" %[^\n]", b1.author);

    printf("Enter price: ");
    scanf("%f", &b1.price);

    printf("\n----- Book Details -----\n");
    printf("Title  : %s\n", b1.title);
    printf("Author : %s\n", b1.author);
    printf("Price  : %.2f\n", b1.price);

    return 0;
}