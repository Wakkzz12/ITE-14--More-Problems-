#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

void createList(int n, Node **head, Node **last);
void insertAtStart(int val, Node **head, Node **last);
void insertAtEnd(int val, Node **head, Node **last);
void insertAtPos(int val, int pos, Node **head, Node **last);
void displayList(Node *head, Node *last);

int main() {
    Node *head = NULL;
    Node *last = NULL;
    int n, chsn = 1, val, pos;

    while (chsn != 0) {
        printf("1 for create list\n2 for insertion at start\n3 for insertion at end\n4 for insertion at position\n0 exit\n\nChoice: ");
        scanf("%d", &chsn);

        if (chsn == 1) {
            printf("How many nodes: ");
            scanf("%d", &n);
            createList(n, &head, &last);
            displayList(head, last);
        }
        else if (chsn == 2) {
            printf("Enter the value for first node: ");
            scanf("%d", &val);
            insertAtStart(val, &head, &last);
            displayList(head, last);
        }
        else if (chsn == 3) {
            printf("Enter the value for last node: ");
            scanf("%d", &val);
            insertAtEnd(val, &head, &last);
            displayList(head, last);
        }
        else if (chsn == 4) {
            printf("Enter the position you want to insert: ");
            scanf("%d", &pos);
            printf("Enter the value you want to insert: ");
            scanf("%d", &val);
            insertAtPos(val, pos, &head, &last);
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

    *head = (Node *)malloc(sizeof(Node));

    if (*head == NULL) {
        printf("Memory Allocation Failed!\n");
        exit(0);
    }

    printf("Enter node for node 1: ");
    scanf("%d", &data);

    (*head)->data = data;
    (*head)->prev = NULL;
    (*head)->next = NULL;

    *last = *head;

    for (i = 2; i <= n; i++) {
        temp = (Node *)malloc(sizeof(Node));

        if (temp == NULL) {
            printf("Memory Allocation Failed!\n");
            return;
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

void insertAtStart(int val, Node **head, Node **last) {
    Node *newnode = (Node*)malloc(sizeof(Node));
    if(newnode == NULL){
        printf("Memory Allocation Failed!\n");
        return;
    }

    newnode->data = val;
    newnode->next = *head;
    newnode->prev = NULL;

    if(*head == NULL){
        *head = *last = newnode;
    }
    else{
        (*head)->prev = newnode;
        *head = newnode;
    }
}

void insertAtEnd(int val, Node **head, Node **last) {
    Node *newnode = (Node*)malloc(sizeof(Node));
    if(newnode == NULL){
        printf("Memory Allocation Failed!\n");
        exit(0);
    }

    newnode->data = val;
    newnode->next = NULL;

    if(*last == NULL){
        *last = *head = newnode;
        newnode->prev = NULL;
    }
    else{
        newnode->prev = *last;
        (*last)->next = newnode;
        *last = newnode;
    }
}

void insertAtPos(int val, int pos, Node **head, Node **last) {
    if(*head == NULL){
        printf("No LIST!\n");
        insertAtStart(val, head, last);
        return;
    }

    Node *newnode = (Node*)malloc(sizeof(Node));
    if(newnode == NULL){
        perror("Memory Allocation Failed!\n");
        exit(0);
    }

    newnode->data = val;

    if(pos == 1){
        insertAtStart(val, head, last);
        return;
    }

    Node *temp = *head;
    int i;

    for(i = 1; temp != NULL && i < pos - 1; i++){
        temp = temp->next;
    }

    if(temp == NULL){
        printf("Position out of range!\n");
        return;
    }

    if(temp == *last){
        insertAtEnd(val, head, last);
        return;
    }

    newnode->next = temp->next;
    newnode->prev = temp;
    temp->next->prev = newnode;
    temp->next = newnode;
}

void displayList(Node *head, Node *last) {
    Node *temp = head;

    if (head == NULL || last == NULL) {
        printf("Error! No List!\n");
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
