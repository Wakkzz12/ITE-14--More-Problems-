#include <stdio.h>
#include <stdlib.h>

typedef struct Linklst {
    int data;
    struct Linklst *next;
} Linklst;

Linklst *createLinkList(int n);
void display_list(Linklst *head);
void insert_at_pos(Linklst **head, int new_data, int pos);
void insert_end_list(Linklst **head, int new_data);
void delete_node(Linklst **head, int key);
void reverse_link_list(Linklst **head);
int search_by_list(Linklst *head, int val);
void free_list(Linklst **head);

int main() {
    Linklst *head = NULL;
    int choice, n, data, pos, key, result;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Create Linked List\n");
        printf("2. Display List\n");
        printf("3. Insert at Position\n");
        printf("4. Insert at End\n");
        printf("5. Delete Node\n");
        printf("6. Reverse List\n");
        printf("7. Search Element\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &n);
                head = createLinkList(n);
                break;
            case 2:
                display_list(head);
                break;
            case 3:
                printf("Enter data: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &pos);
                insert_at_pos(&head, data, pos);
                break;
            case 4:
                printf("Enter data: ");
                scanf("%d", &data);
                insert_end_list(&head, data);
                break;
            case 5:
                printf("Enter data to delete: ");
                scanf("%d", &key);
                delete_node(&head, key);
                break;
            case 6:
                reverse_link_list(&head);
                break;
            case 7:
                printf("Enter value to search: ");
                scanf("%d", &data);
                result = search_by_list(head, data);
                if (result != -1)
                    printf("%d found at position %d\n", data, result);
                else
                    printf("%d not found\n", data);
                break;
            case 8:
                free_list(&head);
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}

Linklst *createLinkList(int n) {
    Linklst *head = NULL, *temp = NULL, *p = NULL;
    for (int i = 0; i < n; i++) {
        temp = (Linklst *)malloc(sizeof(Linklst));
        if (!temp) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &temp->data);
        temp->next = NULL;
        if (!head)
            head = temp;
        else {
            p = head;
            while (p->next)
                p = p->next;
            p->next = temp;
        }
    }
    return head;
}

void display_list(Linklst *head) {
    Linklst *p = head;
    while (p) {
        printf("%d", p->data);
        if (p->next)
            printf(" -> ");
        p = p->next;
    }
    printf(" -> NULL\n");
}

void insert_at_pos(Linklst **head, int new_data, int pos) {
    Linklst *new_node = (Linklst *)malloc(sizeof(Linklst));
    new_node->data = new_data;
    new_node->next = NULL;
    if (pos == 1) {
        new_node->next = *head;
        *head = new_node;
        return;
    }
    Linklst *temp = *head;
    for (int i = 1; temp && i < pos - 1; i++)
        temp = temp->next;
    if (!temp)
        return;
    new_node->next = temp->next;
    temp->next = new_node;
}

void insert_end_list(Linklst **head, int new_data) {
    Linklst *new_node = (Linklst *)malloc(sizeof(Linklst));
    new_node->data = new_data;
    new_node->next = NULL;
    if (!*head) {
        *head = new_node;
        return;
    }
    Linklst *temp = *head;
    while (temp->next)
        temp = temp->next;
    temp->next = new_node;
}

void delete_node(Linklst **head, int key) {
    Linklst *temp = *head, *prev = NULL;
    if (temp && temp->data == key) {
        *head = temp->next;
        free(temp);
        return;
    }
    while (temp && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (!temp)
        return;
    prev->next = temp->next;
    free(temp);
}

void reverse_link_list(Linklst **head) {
    Linklst *prev = NULL, *temp = *head, *next = NULL;
    while (temp) {
        next = temp->next;
        temp->next = prev;
        prev = temp;
        temp = next;
    }
    *head = prev;
}

int search_by_list(Linklst *head, int val) {
    Linklst *p = head;
    int pos = 1;
    while (p) {
        if (p->data == val)
            return pos;
        p = p->next;
        pos++;
    }
    return -1;
}

void free_list(Linklst **head) {
    Linklst *temp;
    while (*head) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

