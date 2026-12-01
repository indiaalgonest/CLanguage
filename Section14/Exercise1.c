/* Exercise 1: Basic Structure - Book
   Compile: gcc -Wall -Wextra exercise1_book.c -o ex1 */
#include <stdio.h>

struct Book {
    char title[100];
    char author[50];
    float price;
};

int main() {
    struct Book b1;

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
