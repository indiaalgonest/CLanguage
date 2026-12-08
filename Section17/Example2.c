/* Section 17, Lecture 3: Displaying a Linked List  (demo for slide 15)
 *
 * Compile:  gcc -Wall -Wextra -o display_list lecture3_display_list_demo.c
 * Run:      ./display_list
 *
 * The program also contains two deliberate mistakes (steps 4 and 5) written as
 * separate functions so you can see what goes wrong. The crash in step 5 only
 * runs when you pass the word "crash" on the command line.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int data;
    struct Node *next;
};

/* Function to create a new node */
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

/* The proper display function */
void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node *temp = head;

    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;              /* move to the next node */
    }
    printf("NULL\n");
}

/* Step 3: the same loop, but it shows where temp is on every pass */
void displayTrace(struct Node *head) {
    struct Node *temp = head;
    int pass = 1;
    while (temp != NULL) {
        printf("pass %d: temp is at the node holding %d\n", pass, temp->data);
        temp = temp->next;
        pass++;
    }
    printf("temp is NULL: the loop stops\n");
}

/* Step 4 (mistake): moves the real head pointer */
void displayMovingHead(struct Node **headRef) {
    while (*headRef != NULL) {
        printf("%d -> ", (*headRef)->data);
        *headRef = (*headRef)->next;
    }
    printf("NULL\n");
}

/* Step 5 (mistake): the wrong loop condition, temp->next != NULL */
void displayWrongCondition(struct Node *head) {
    struct Node *temp = head;
    printf("Linked List: ");
    while (temp->next != NULL) {        /* stops one node too early; crashes on an empty list */
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* Bonus: the same traversal pattern can count and add up */
int countNodes(struct Node *head) {
    int count = 0;
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        count++;
    return count;
}

int sumNodes(struct Node *head) {
    int sum = 0;
    for (struct Node *temp = head; temp != NULL; temp = temp->next)
        sum += temp->data;
    return sum;
}

static void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

static struct Node *buildList(void) {
    struct Node *head = createNode(10);
    head->next = createNode(20);
    head->next->next = createNode(30);
    head->next->next->next = createNode(40);
    return head;
}

int main(int argc, char *argv[]) {
    struct Node *head = NULL;

    if (argc > 1 && strcmp(argv[1], "crash") == 0) {
        printf("Step 5 with an empty list:\n");
        fflush(stdout);
        displayWrongCondition(head);        /* head is NULL: crash */
        return 0;
    }

    /* Step 1: display a list */
    printf("Step 1: display\n");
    head = buildList();
    display(head);
    printf("\n");

    /* Step 2: the empty list */
    printf("Step 2: empty list\n");
    display(NULL);
    printf("\n");

    /* Step 3: watch temp move */
    printf("Step 3: temp moving through the list\n");
    displayTrace(head);
    printf("\n");

    /* Step 4: moving head loses the list */
    printf("Step 4: moving the real head pointer (mistake)\n");
    struct Node *copy = head;               /* only so we can free the nodes afterwards */
    displayMovingHead(&head);
    printf("head is now %s\n", head == NULL ? "NULL" : "not NULL");
    display(head);
    head = copy;
    printf("\n");

    /* Step 5: wrong loop condition */
    printf("Step 5: loop condition temp->next != NULL (mistake)\n");
    displayWrongCondition(head);
    printf("(the last node, 40, is missing)\n\n");

    /* Bonus: same pattern, other jobs */
    printf("Bonus: same loop, other jobs\n");
    printf("Nodes: %d\n", countNodes(head));
    printf("Sum: %d\n", sumNodes(head));

    freeList(head);
    printf("\nRun with the word crash to see step 5 on an empty list.\n");
    return 0;
}