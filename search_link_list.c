#include <stdio.h>
#include <stdlib.h>

typedef struct Linklst{

    int data;
    struct Linklst *next;

}Linklst;

Linklst *createLinkList(int n);
void display_list(Linklst *head);
int search_by_list(Linklst **head, int val);
void free_list(Linklst *head);


int main(){

    int n, val;
    Linklst *head = NULL;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    head = createLinkList(n);
    display_list(head);

    printf("Enter the value you want to search: ");
    scanf("%d", &val);

    int res = search_by_list(&head, val);

    printf("%d is at position %d!\n", val, res);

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

int search_by_list(Linklst **head, int val){

    Linklst *p = *head;
    int pos = 1;

    while(p != NULL){
        if(p!= NULL && p->data == val){
            return pos;
        }
        p = p->next;
        pos++;
    }

    return pos;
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
