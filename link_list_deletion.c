#include <stdio.h>
#include <stdlib.h>


typedef struct Linklst{

    int data;
    struct Linklst *next;

}Linklst;

Linklst *createLinkList(int n);
void display_list(Linklst *head);
void link_list_deletion(Linklst **head, int key);
void free_list(Linklst *head);

int main(){

    int n, key;
    Linklst *head = NULL;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    head = createLinkList(n);
    display_list(head);

    printf("\n");

    printf("Enter the data you want to delete: ");
    scanf("%d", &key);

    link_list_deletion(&head, key);
    display_list(head);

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
            perror("Memory Allocation Failed!\n");
            free(temp);
            exit(0);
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

void link_list_deletion(Linklst **head, int key){

    Linklst *temp = *head;
    Linklst *prev = NULL;


    if(temp != NULL && temp->data == key){
        *head = temp->next;
        return;
    }

    while(temp != NULL && temp->data != key){
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL){
        printf("Value %d not found in the list!\n", key);
        return;
    }

    prev->next = temp->next;

}

void display_list(Linklst *head){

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
}

void free_list(Linklst *head){

    Linklst *temp;
    while(head != NULL){
        temp = head;
        head = head->next;
        free(temp);
    }
}



