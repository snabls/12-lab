#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ISBN_LENGTH 30

typedef struct Book { 
    char isbn[ISBN_LENGTH]; 
    int loans; 
    struct Book *next; 
} Book;

typedef struct { 
    Book *head; 
} Library;

void initialize_library(Library *library) { 
    /* TODO */
    library->head = NULL;
}

/* A parita' di prestiti, inserisce dopo i libri gia' presenti. */
int add_book(Library *library, const char *isbn, int loans) {
    /* TODO */
    Book * node, *curr, *prev;

    /*Controllo lunghezza ISBN*/
    if(strlen(isbn) >= ISBN_LENGTH){
        return 0;
    }

    node = (Book *) malloc(sizeof(*node));
    if(node==NULL){
        return 0;
    }
    strcpy(node->isbn, isbn);
    node->loans = loans;
    curr = library->head;
    prev = NULL;
    while (curr!=NULL && curr->loans>=loans)
    {
        prev = curr;
        curr = curr->next;
    }
    node->next = curr;
    if(prev == NULL){
        library->head = node;
    }else{
        prev->next = node;
    }
    return 1;
}
Book *search_book(Book *head, const char *isbn) {
    /* TODO */
    if (head == NULL)
    {
        return NULL;
    }
    
    if(strcmp(head->isbn, isbn)==0){
        return head;
    }
    return search_book(head->next, isbn);
}
int remove_books(Library *library, int threshold) {
    /* TODO */
    Book *curr, *prev=NULL, *old;
    int count = 0;
    curr = library->head;
    while (curr!=NULL)
    {
        if(curr->loans < threshold){
            old = curr;
            if(prev == NULL){
                library->head = curr->next;
            }else{
                prev->next = old->next;
            }
            curr = curr->next;
            free(old);
            count++;
        }else{
            prev = curr;
            curr = curr->next;
            
        }
        
    }
    
    return count;
}
void print_library(const Library *library) {
    Book *p = library->head;
    while (p != NULL) { printf("%s: %d\n", p->isbn, p->loans); p = p->next; }
}
void destroy_library(Library *library) {
    Book *p;
    while (library->head != NULL) { p = library->head; library->head = p->next; free(p); }
}
int main(void) {
    Library library;
    Book *found;
    initialize_library(&library);
    if (!add_book(&library,"A",5) || !add_book(&library,"B",12) || !add_book(&library,"C",2) || !add_book(&library,"D",5)) { destroy_library(&library); return 1; }
    print_library(&library);
    found = search_book(library.head,"A");
    if (found != NULL) printf("Trovato: %s\n",found->isbn);
    printf("Rimossi: %d\n",remove_books(&library,6));
    print_library(&library);
    destroy_library(&library);
    return 0;
}
