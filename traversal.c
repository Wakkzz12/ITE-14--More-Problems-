#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

void create_doub(int n, Node **head, Node **last);
void display_First(Node *head);
void display_End(Node *last);

int main() {
    Node *head = NULL;
    Node *last = NULL;
    int n;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    create_doub(n, &head, &last);

    if (head != NULL) {
        printf("\nDoubly Linked List from First to Last:\n");
        display_First(head);

        printf("\nDoubly Linked List from Last to First:\n");
        display_End(last);
    } else {
        printf("Failed to create the linked list!\n");
    }

    return 0;
}

void create_doub(int n, Node **head, Node **last) {
    Node *temp;
    int i, data;

    if(n < 1){
        *head = NULL;
        *last = NULL;
        return;
    }

    *head = (Node*)malloc(sizeof(Node));
    if(*head == NULL){
        printf("Memory Allocation Failed!\n");
        exit(0);
    }

    printf("Enter data for node 1: ");
    scanf("%d", &data);

    (*head)->data = data;
    (*head)->next = NULL;
    (*head)->prev = NULL;

    *last = *head;

    for(i = 2; i <= n; i++){
        temp = (Node*)malloc(sizeof(Node));
        if(temp == NULL){
            printf("Memory Allocation Failed!\n");
            exit(0);
        }

        printf("Enter data for node %d: ", i);
        scanf("%d", &data);

        temp->data = data;
        temp->prev = *last;
        temp->next = NULL;

        (*last)->next = temp;
        *last = temp;
    }
}

void display_First(Node *head) {
    Node *temp = head;

    if (head == NULL) {
        printf("The list is empty!\n");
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

void display_End(Node *last) {
    Node *temp = last;

    if (last == NULL) {
        printf("The list is empty!\n");
        return;
    }

    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->prev != NULL) {
            printf(" <-> ");
        } else {
            printf(" <-> NULL");
        }
        temp = temp->prev;
    }
    printf("\n");
}
