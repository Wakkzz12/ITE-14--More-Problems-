#include <stdio.h>
#include <stdlib.h>


typedef struct Linklst{
    int data;
    struct Linklst* next;
}Linklst;

Linklst *createLinkList(int n);
void display_list(Linklst *head);

int main(){
    int n;
    Linklst *head = NULL;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    head = createLinkList(n);

    display_list(head);

    return 0;

}

Linklst* createLinkList(int n){

    int i;
    Linklst *head = NULL;
    Linklst *temp = NULL;
    Linklst *p = NULL;


    for(i = 0; i < n ; i++){
        temp = (Linklst*)malloc(sizeof(Linklst));
        if(!temp){
            printf("Memory allocation failed!\n");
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

void display_list(Linklst *head){

    Linklst* p = head;

    while(p != NULL){
        printf("%d", p->data);
        if(p->next != NULL){
            printf(" -> ");
        }
        p = p->next;
    }

    printf("\n");

}
