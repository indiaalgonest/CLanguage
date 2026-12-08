#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node* createNode(int value) {
    struct Node *n = malloc(sizeof(struct Node));
    if (n == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    n->data = value;
    n->next = NULL;
    return n;
}

void display(struct Node *head) {
    printf("Linked List: ");
    for (struct Node *t = head; t != NULL; t = t->next)
        printf("%d -> ", t->data);
    printf("NULL\n");
}

int countNodes(struct Node *head) {
    int c = 0;
    for (struct Node *t = head; t != NULL; t = t->next) c++;
    return c;
}

int search(struct Node *head, int value) {
    int pos = 1;
    for (struct Node *t = head; t != NULL; t = t->next, pos++)
        if (t->data == value) return pos;
    return -1;
}

struct Node* insertAtBeginning(struct Node *head, int value) {
    struct Node *n = createNode(value);
    n->next = head;
    return n;
}

struct Node* insertAtEnd(struct Node *head, int value) {
    struct Node *n = createNode(value);
    if (head == NULL) return n;
    struct Node *t = head;
    while (t->next != NULL) t = t->next;
    t->next = n;
    return head;
}

struct Node* insertAtPosition(struct Node *head, int value, int position) {
    if (position < 1 || position > countNodes(head) + 1) {
        printf("Invalid position.\n");
        return head;
    }
    if (position == 1) return insertAtBeginning(head, value);
    struct Node *t = head;
    for (int i = 1; i < position - 1; i++) t = t->next;
    struct Node *n = createNode(value);
    n->next = t->next;
    t->next = n;
    return head;
}

struct Node* deleteFromBeginning(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }
    struct Node *temp = head;
    head = head->next;
    free(temp);
    return head;
}

struct Node* deleteFromEnd(struct Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }
    if (head->next == NULL) {
        free(head);
        return NULL;
    }
    struct Node *temp = head;
    while (temp->next->next != NULL) temp = temp->next;
    free(temp->next);
    temp->next = NULL;
    return head;
}

struct Node* deleteFromPosition(struct Node *head, int position) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }
    if (position < 1) {
        printf("Invalid position.\n");
        return head;
    }
    if (position == 1) return deleteFromBeginning(head);
    struct Node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; i++) temp = temp->next;
    if (temp == NULL || temp->next == NULL) {
        printf("Position out of range.\n");
        return head;
    }
    struct Node *nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    free(nodeToDelete);
    return head;
}

struct Node* deleteByValue(struct Node *head, int value) {
    if (head == NULL) {
        printf("List is empty.\n");
        return NULL;
    }
    if (head->data == value) return deleteFromBeginning(head);
    struct Node *prev = head;
    while (prev->next != NULL && prev->next->data != value)
        prev = prev->next;
    if (prev->next == NULL) {
        printf("Value not found.\n");
        return head;
    }
    struct Node *nodeToDelete = prev->next;
    prev->next = nodeToDelete->next;
    free(nodeToDelete);
    return head;
}

struct Node* reverseList(struct Node *head) {
    struct Node *prev = NULL, *cur = head;
    while (cur != NULL) {
        struct Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

int readInt(const char *prompt, int *out) {
    printf("%s", prompt);
    if (scanf("%d", out) == 1) return 1;
    if (feof(stdin)) return -1;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    printf("Please enter a number.\n");
    return 0;
}

void printMenu(void) {
    printf("\n===== LINKED LIST MENU =====\n");
    printf(" 1. Insert at beginning\n");
    printf(" 2. Insert at end\n");
    printf(" 3. Insert at position\n");
    printf(" 4. Delete from beginning\n");
    printf(" 5. Delete from end\n");
    printf(" 6. Delete from position\n");
    printf(" 7. Delete by value\n");
    printf(" 8. Search a value\n");
    printf(" 9. Count nodes\n");
    printf("10. Display list\n");
    printf("11. Reverse list\n");
    printf("12. Delete entire list\n");
    printf(" 0. Exit\n");
}

int main(void) {
    struct Node *head = NULL;
    int choice, value, position, r;

    for (;;) {
        printMenu();
        r = readInt("Enter your choice: ", &choice);
        if (r < 0) break;
        if (r == 0) continue;

        switch (choice) {
        case 1:
            if (readInt("Value: ", &value) != 1) break;
            head = insertAtBeginning(head, value);
            display(head);
            break;
        case 2:
            if (readInt("Value: ", &value) != 1) break;
            head = insertAtEnd(head, value);
            display(head);
            break;
        case 3:
            if (readInt("Value: ", &value) != 1) break;
            if (readInt("Position (1 to n+1): ", &position) != 1) break;
            head = insertAtPosition(head, value, position);
            display(head);
            break;
        case 4:
            head = deleteFromBeginning(head);
            display(head);
            break;
        case 5:
            head = deleteFromEnd(head);
            display(head);
            break;
        case 6:
            if (readInt("Position (1 to n): ", &position) != 1) break;
            head = deleteFromPosition(head, position);
            display(head);
            break;
        case 7:
            if (readInt("Value to delete: ", &value) != 1) break;
            head = deleteByValue(head, value);
            display(head);
            break;
        case 8:
            if (readInt("Value to search: ", &value) != 1) break;
            position = search(head, value);
            if (position == -1) printf("%d not found.\n", value);
            else printf("%d found at position %d.\n", value, position);
            break;
        case 9:
            printf("Total nodes: %d\n", countNodes(head));
            break;
        case 10:
            display(head);
            break;
        case 11:
            head = reverseList(head);
            display(head);
            break;
        case 12:
            freeList(head);
            head = NULL;
            printf("List deleted.\n");
            break;
        case 0:
            freeList(head);
            printf("Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    freeList(head);
    return 0;
}