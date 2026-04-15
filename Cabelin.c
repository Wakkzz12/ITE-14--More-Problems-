#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1000
#define MAX_BOOKS 100
#define FILE_NAME "cabelin.txt"
#define FILE_NAME_CM "commands.txt"

typedef struct {
    char title[80];
    char author[80];
    int is_borrowed;
    int shelve;
} Book;

Book *books[MAX_BOOKS];
int all_books = 0;

void load_books_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        perror("Error! File does not exist!\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), file) && strcmp(line, "END\n") != 0) {
        Book *b = malloc(sizeof(Book));
        sscanf(line, "\"%[^\"]\" by %[^\n]", b->title, b->author);
        b->is_borrowed = 0;
        b->shelve = 1;
        books[all_books++] = b;
    }
    fclose(file);
}

void shelve_books();

void load_from_commands() {
    FILE *file = fopen(FILE_NAME_CM, "r");
    if (!file) {
        perror("Error! File does not exist!\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), file) && strncmp(line, "END", 3) != 0) {
        char title[80];
        if (sscanf(line, "BORROW \"%[^\"]\"", title) == 1) {
            for (int i = 0; i < all_books; i++) {
                if (strcmp(books[i]->title, title) == 0 && !books[i]->is_borrowed) {
                    books[i]->is_borrowed = 1;
                    books[i]->shelve = 0;
                    break;
                }
            }
        } else if (sscanf(line, "RETURN \"%[^\"]\"", title) == 1) {
            for (int i = 0; i < all_books; i++) {
                if (strcmp(books[i]->title, title) == 0 && books[i]->is_borrowed) {
                    books[i]->is_borrowed = 0;
                    break;
                }
            }
        } else if (strcmp(line, "SHELVE\n") == 0) {
            shelve_books();
        }
    }
    fclose(file);
}

int compare_books(const void *a, const void *b) {
    Book *book1 = *(Book **)a;
    Book *book2 = *(Book **)b;

    int author_cmp = strcmp(book1->author, book2->author);
    if (author_cmp == 0) {
        return strcmp(book1->title, book2->title);
    }
    return author_cmp;
}

void shelve_books() {
    Book *available[MAX_BOOKS];
    int available_count = 0;

    for (int i = 0; i < all_books; i++) {
        if (!books[i]->is_borrowed) {
            available[available_count++] = books[i];
        }
    }

    qsort(available, available_count, sizeof(Book *), compare_books);

    for (int i = 0; i < available_count; i++) {
        if (i == 0){
            if (available[i]->shelve == 0){
                printf("Put \"%s\" first\n", available[i]->title);
            }
        }
         else {
                printf("Put \"%s\" after \"%s\"\n", available[i]->title, available[i - 1]->title);
            }

        available[i]->shelve = 1;
    }

    printf("END\n");
}

void free_memory() {
    for (int i = 0; i < all_books; i++) {
        free(books[i]);
    }
}

int main() {
    load_books_from_file();
    load_from_commands();
    free_memory();

    return 0;
}
