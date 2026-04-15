#include <stdio.h>
#include <stdlib.h>

typedef struct Linklst{

    int data;
    struct Linklst *next;

}Linklst;


Linklst *createLinkList(int n);
void printList(Linklst *head);
void insert_end_list(Linklst **head, int new_data);
void free_list(Linklst *head);

int main(){

    int n, new_data;
    Linklst *head = NULL;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    head = createLinkList(n);
    printList(head);

    printf("Enter new data to insert: ");
    scanf("%d", &new_data);

    insert_end_list(&head, new_data);

    printList(head);

    free_list(head);

    return 0;
}

Linklst *createLinkList(int n){

    Linklst *head = NULL;
    Linklst *temp = NULL;
    Linklst *p = NULL;
    int i;

    for(i = 0; i < n; i++){
        temp = (Linklst*)malloc(sizeof(Linklst));
        if(!temp){
            printf("Memory Allocation Failed!\n");
            exit(1);
        }
        printf("Enter the data for node %d: ", i + 1);
        scanf("%d", &(temp->data));
        temp->next = NULL;


        if(head == NULL){
            head = temp;
        }
        else{
            p = head;
            while(p->next != NULL){
                p = p->next;
            }
            p->next = temp;
        }
    }


    return head;

}

void insert_end_list(Linklst **head, int new_data){

    Linklst *new_node = (Linklst*)malloc(sizeof(Linklst));
    if(new_node == NULL){
        printf("Memory Allocation Failed!\n");
        exit(1);
    }

    new_node->data = new_data;
    new_node->next = NULL;

    if(*head == NULL){
        *head = new_node;
        return;
    }

    Linklst *temp = *head;

    while(temp->next != NULL){
        temp = temp->next;
    }

    temp->next = new_node;

}

void printList(Linklst *head){

    Linklst *p = head;

    while(p != NULL){
        printf("%d", p->data);
            if(p->next != NULL){
                printf(" -> ");
            }
            else{
                printf(" -> NULL");
            }
        p = p->next;
    }

    printf("\n");
}

void free_list(Linklst *head){

    Linklst *temp;
    while(head != NULL){
        temp = head;
        head = head->next;
        free(temp);
    }
}

