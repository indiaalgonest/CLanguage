/* Section 17, Lecture 5: Delete Operations  
 *
 * Compile:  gcc -Wall -Wextra -o delete_demo lecture5_delete_demo.c
 * Run:      ./delete_demo
 *
 * Notes:
 *  - deleteFromPosition rejects position < 1. Without that check, position 0
 *    would delete the SECOND node (step 5 shows this).
 *  - deleteByValue is the bonus operation (the script describes it but shows
 *    no code, so this version is written for the demo).
 *  - Two deliberate mistakes are available from the command line.
 *    Compile with -fsanitize=address to see what goes wrong:
 *        gcc -fsanitize=address -g -o delete_demo lecture5_delete_demo.c
 *        ./delete_demo uaf     (free the node BEFORE reading head->next)
 *        ./delete_demo leak    (forget to call free)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*) malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

/* Insert at the end (from Lecture 4), used to build the test lists */
struct Node* insertAtEnd(struct Node *head, int value) {
    struct Node *newNode = createNode(value);
    if (head == NULL)
        return newNode;
    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node *temp = head;
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

static void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

/* Build a list from an array of values */
static struct Node* build(const int values[], int n) {
    struct Node *head = NULL;
    for (int i = 0; i < n; i++)
        head = insertAtEnd(head, values[i]);
    return head;
}

/* 1. Delete from the beginning: O(1) */
struct Node* deleteFromBeginning(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    struct Node *temp = head;       /* remember the old first node */
    head = head->next;              /* move head to the next node */
    free(temp);                     /* free the old first node */

    return head;
}

/* 2. Delete from the end */
struct Node* deleteFromEnd(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    if (head->next == NULL) {       /* only one node */
        free(head);
        return NULL;
    }

    struct Node *temp = head;
    while (temp->next->next != NULL) {      /* stop on the second-last node */
        temp = temp->next;
    }

    free(temp->next);               /* free the last node */
    temp->next = NULL;

    return head;
}

/* 3. Delete from a position (the first node is position 1) */
struct Node* deleteFromPosition(struct Node *head, int position) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    if (position < 1) {
        printf("Invalid position.\n");
        return head;
    }

    if (position == 1) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    struct Node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;          /* walk to the node just before the position */
    }

    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range.\n");
        return head;
    }

    struct Node *nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;        /* skip over the node ... */
    free(nodeToDelete);                     /* ... then free it */

    return head;
}

/* 4. Bonus: delete the first node holding a given value */
struct Node* deleteByValue(struct Node *head, int value) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }

    if (head->data == value)
        return deleteFromBeginning(head);

    struct Node *prev = head;
    while (prev->next != NULL && prev->next->data != value) {
        prev = prev->next;
    }

    if (prev->next == NULL) {
        printf("Value not found.\n");
        return head;
    }

    struct Node *nodeToDelete = prev->next;
    prev->next = nodeToDelete->next;
    free(nodeToDelete);

    return head;
}

/* Mistake: the script's deleteFromPosition WITHOUT the position < 1 check */
struct Node* deleteFromPositionNoGuard(struct Node *head, int position) {
    if (head == NULL)
        return NULL;
    if (position == 1) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
        return head;
    }
    struct Node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range.\n");
        return head;
    }
    struct Node *nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    free(nodeToDelete);
    return head;
}

/* Mistake: free first, then read head->next (use after free) */
struct Node* deleteFromBeginningUseAfterFree(struct Node *head) {
    free(head);
    head = head->next;              /* WRONG: head was just freed */
    return head;
}

/* Mistake: unlink the node but never free it (memory leak) */
struct Node* deleteFromBeginningNoFree(struct Node *head) {
    head = head->next;              /* the old first node is lost */
    return head;
}

int main(int argc, char *argv[]) {
    struct Node *head = NULL;

    if (argc > 1 && strcmp(argv[1], "uaf") == 0) {
        int v[] = { 10, 20, 30 };
        head = build(v, 3);
        head = deleteFromBeginningUseAfterFree(head);
        display(head);
        freeList(head);
        return 0;
    }
    if (argc > 1 && strcmp(argv[1], "leak") == 0) {
        int v[] = { 10, 20, 30 };
        head = build(v, 3);
        head = deleteFromBeginningNoFree(head);
        display(head);
        freeList(head);
        return 0;
    }

    /* Step 1: delete from the beginning */
    printf("Step 1: delete from the beginning\n");
    int a[] = { 10, 20, 30 };
    head = build(a, 3);
    display(head);
    head = deleteFromBeginning(head);
    printf("After deleting from the beginning: ");
    display(head);
    freeList(head);
    head = deleteFromBeginning(NULL);
    printf("\n");

    /* Step 2: delete from the end */
    printf("Step 2: delete from the end\n");
    int b[] = { 10, 20, 30, 40 };
    head = build(b, 4);
    display(head);
    head = deleteFromEnd(head);
    printf("After deleting from the end: ");
    display(head);
    freeList(head);
    head = insertAtEnd(NULL, 5);
    head = deleteFromEnd(head);
    printf("Single node, after deleting from the end: ");
    display(head);
    head = deleteFromEnd(head);
    printf("\n");

    /* Step 3: delete from a position */
    printf("Step 3: delete from a position\n");
    int c[] = { 10, 20, 30, 40, 50 };
    head = build(c, 5);
    display(head);
    head = deleteFromPosition(head, 3);
    printf("After deleting position 3: ");
    display(head);
    head = deleteFromPosition(head, 1);
    printf("After deleting position 1: ");
    display(head);
    head = deleteFromPosition(head, 3);
    printf("After deleting position 3 (the last node): ");
    display(head);
    head = deleteFromPosition(head, 5);
    head = deleteFromPosition(head, 0);
    freeList(head);
    printf("\n");

    /* Step 4: bonus, delete by value */
    printf("Step 4: delete by value\n");
    int d[] = { 10, 20, 30, 40 };
    head = build(d, 4);
    display(head);
    head = deleteByValue(head, 30);
    printf("After deleting value 30: ");
    display(head);
    head = deleteByValue(head, 10);
    printf("After deleting value 10 (the first node): ");
    display(head);
    head = deleteByValue(head, 99);
    freeList(head);
    printf("\n");

    /* Step 5: position 0 without the guard */
    printf("Step 5: position 0 without the position < 1 check (mistake)\n");
    int e[] = { 10, 20, 30 };
    head = build(e, 3);
    display(head);
    head = deleteFromPositionNoGuard(head, 0);
    printf("After deleting position 0: ");
    display(head);
    freeList(head);

    printf("\nRun with the word uaf or leak (and -fsanitize=address) to see the memory mistakes.\n");
    return 0;
}