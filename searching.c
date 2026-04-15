#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

void createList(int n, Node **head, Node **last);
void search(Node *head, int key);
void displayList(Node *head);

int main() {
    Node *head = NULL, *last = NULL;
    int n, choice = 1, val;

    while (choice != 0) {
        printf("\n1 for create list\n2 for searching\n3 for display\n0 for exit\n\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("How many nodes: ");
            scanf("%d", &n);
            createList(n, &head, &last);
        }
        else if (choice == 2) {
            printf("Enter the value you want to search: ");
            scanf("%d", &val);
            search(head, val);
        }
        else if (choice == 3) {
            displayList(head);
        }
    }

    return 0;
}

void createList(int n, Node **head, Node **last) {
    Node *temp = NULL;
    int i, data;

    if(n < 1){
        *head = *last = NULL;
         return;
    }

    *head = (Node*)malloc(sizeof(Node));
    if(*head == NULL){
        perror("Memory Allocation Failed!\n");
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
        printf("Enter data for node %d: ", i);
        scanf("%d", &data);

        temp->data = data;
        temp->next = NULL;
        temp->prev = *last;

        (*last)->next = temp;
        *last = temp;
    }
}

void search(Node *head, int key) {
    Node *temp = head;
    int pos = 1;

    while (temp != NULL) {
        if (temp->data == key) {
            printf("Value %d found at position %d\n", key, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }

    printf("Value %d not found in the list.\n", key);
}

void displayList(Node *head) {
    Node *temp = head;

    if (head == NULL) {
        printf("Error! No List!\n");
        return;
    }

    printf("List: ");
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) {
            printf(" <-> ");
        }
        temp = temp->next;
    }
    printf("\n");
}
