#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

void createList(int n, Node **head, Node **last);
void deleteAtStart(Node **head, Node **last);
void deleteAtEnd(Node **head, Node **last);
void deleteAtPos(int pos, Node **head, Node **last);
void displayList(Node *head, Node *last);

int main() {
    Node *head = NULL;
    Node *last = NULL;
    int n, chsn = 1, pos;

    while (chsn != 0) {
        printf("1. Create list\n2. Delete from start\n3. Delete from end\n4. Delete at position\n0. Exit\n\nChoice: ");
        scanf("%d", &chsn);

        if (chsn == 1) {
            printf("How many nodes: ");
            scanf("%d", &n);
            createList(n, &head, &last);
            displayList(head, last);
        }
        else if (chsn == 2) {
            deleteAtStart(&head, &last);
            displayList(head, last);
        }
        else if (chsn == 3) {
            deleteAtEnd(&head, &last);
            displayList(head, last);
        }
        else if (chsn == 4) {
            printf("Enter position to delete: ");
            scanf("%d", &pos);
            deleteAtPos(pos, &head, &last);
            displayList(head, last);
        }

        printf("\n\n");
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

void deleteAtStart(Node **head, Node **last) {
    if(*head == NULL){
        printf("Empty List!\n");
        return;
    }

    Node *temp = *head;
    *head = (*head)->next;

    if(*head != NULL){
        (*head)->prev = NULL;
    }
    else{
        *last = NULL;
    }

    free(temp);
}

void deleteAtEnd(Node **head, Node **last) {
    if(*last == NULL){
        printf("Empty List!\n");
        return;
    }

    Node *temp = *last;
    *last = (*last)->prev;

    if(*last != NULL){
        (*last)->next = NULL;
    }
    else{
        *head = NULL;
    }
    free(temp);
}

void deleteAtPos(int pos, Node **head, Node **last) {
    if(*head == NULL){
        printf("Empty List!\n");
        return;
    }

    if(pos == 1){
        deleteAtStart(head, last);
        return;
    }

    Node *temp = *head;
    int i;

    for(i = 1; temp != NULL && i < pos; i++){
        temp = temp->next;
    }

    if(temp == NULL){
        printf("Position out of range!\n");
        return;
    }

    if(temp->next == NULL){
        deleteAtEnd(head, last);
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    free(temp);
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
