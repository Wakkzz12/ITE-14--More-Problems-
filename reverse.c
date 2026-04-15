#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

void createList(int n, Node **head, Node **last);
void reverseList(Node **head, Node **last);
void displayList(Node *head, Node *last);

int main() {
    Node *head = NULL;
    Node *last = NULL;
    int n, chsn = 1;

    while (chsn != 0) {
        printf("1. Create list\n2. Reverse list\n0. Exit\n\nChoice: ");
        scanf("%d", &chsn);

        if (chsn == 1) {
            printf("How many nodes: ");
            scanf("%d", &n);
            createList(n, &head, &last);
            displayList(head, last);
        }
        else if (chsn == 2) {
            reverseList(&head, &last);
            displayList(head, last);
        }
    }

    return 0;
}

void createList(int n, Node **head, Node **last) {
    Node *temp = NULL;
    int i, data;

    if (n < 1) {
        *head = NULL;
        *last = NULL;
        return;
    }

    *head = (Node*)malloc(sizeof(Node));

    if (*head == NULL) {
        printf("Memory Allocation Failed!\n");
        exit(0);
    }

    printf("Enter node 1: ");
    scanf("%d", &data);

    (*head)->data = data;
    (*head)->prev = NULL;
    (*head)->next = NULL;

    *last = *head;

    for (i = 2; i <= n; i++) {
        temp = (Node*)malloc(sizeof(Node));

        printf("Enter node %d: ", i);
        scanf("%d", &data);

        temp->data = data;
        temp->prev = *last;
        temp->next = NULL;

        (*last)->next = temp;
        *last = temp;
    }
}

void reverseList(Node **head, Node **last) {
    if(*head == NULL){
        printf("List is empty!\n");
        return;
    }

    Node *current = *head;
    Node *temp = NULL;

    while(current != NULL){
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }

    temp = *head;
    *head = *last;
    *last = temp;
}

void displayList(Node *head, Node *last) {
    Node *temp = head;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) {
            printf(" <-> ");
        } else {
            printf(" <-> NULL");
        }
        temp = temp->next;
    }
    printf("\n");
}
