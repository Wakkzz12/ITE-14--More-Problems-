#include <stdio.h>x
#include <stdlib.h>


typedef struct Linklst{

    int data;
    struct Linklst *next;

}Linklst;

Linklst *createLinkList(int n);
void display_list(Linklst *head);
void reverse_link_list(Linklst **head);
void free_list(Linklst *head);

int main(){

    int n;
    Linklst *head = NULL;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    head = createLinkList(n);
    display_list(head);

    reverse_link_list(&head);
    display_list(head);

    free_list(head);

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

        printf("Enter your data for node %d: ", i + 1);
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

void reverse_link_list(Linklst **head){

    Linklst *prev = NULL;
    Linklst *temp = *head;
    Linklst *next = NULL;

    while(temp != NULL){
        next = temp->next;//30
        temp->next = prev;//10
        prev = temp;//20
        temp = next;//30
    }

    *head = prev;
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
