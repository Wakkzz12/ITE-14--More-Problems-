#include <stdio.h>
#include <stdlib.h>


typedef struct Linklst{

    int data;
    struct Linklst *next;

}Linklst;

Linklst *createLinkList(int n);
void display_list(Linklst *head);
void insert_at_pos(Linklst **head, int new_data, int pos);
void free_list(Linklst *head);


int main(){

    int n, new_data, pos;
    Linklst *head = NULL;

    printf("Enter how many nodes: ");
    scanf("%d", &n);

    head = createLinkList(n);
    display_list(head);

    printf("Enter the new data to insert: ");
    scanf("%d", &new_data);
    printf("Enter the position to insert: ");
    scanf("%d", &pos);

    insert_at_pos(&head,new_data,pos);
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
            printf("Memory Allocation Failed!\n");
            exit(1);
        }

        printf("Enter data for node %d: ", i + 1);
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
void insert_at_pos(Linklst **head, int new_data, int pos){

    Linklst *new_node = (Linklst*)malloc(sizeof(Linklst));
    if(new_node == NULL){
        perror("Memory Allocation Failed!\n");
        exit(0);
    }

    new_node->data = new_data;
    new_node->next = NULL;

    if(pos == 1){
        new_node->next = *head;
        *head = new_node;
        return;
    }

    Linklst *temp = *head;
    int i;

    for(i = 1; temp != NULL && i < pos - 1; i++){
        temp = temp->next;
    }

    new_node->next = temp->next;
    temp->next = new_node;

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
