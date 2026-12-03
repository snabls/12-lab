#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 3
#define CODE_LENGTH 30

typedef struct Request { 
    char code[CODE_LENGTH]; 
    int duration; 
    struct Request *next; 
} Request;

typedef struct { 
    Request *front, *rear; 
} Queue;

typedef struct { 
    Queue queues[N]; 
} HelpDesk;

void initialize_helpdesk(HelpDesk *desk) {
/* TODO */
}
/* Priorita': 0 alta, 1 media, 2 bassa. */
int add_request(HelpDesk *desk, int priority, const char *code, int duration) {
    /* TODO */
    return 0;
}
int count_requests(const HelpDesk *desk) {
    /* TODO */
    return 0;
}
/* Copia i dati estratti in out e libera il nodo originale. */
int process_request(HelpDesk *desk, Request *out) {
    /* TODO */
    return 0;
}
void destroy_helpdesk(HelpDesk *desk) {
    Request out;
    while (process_request(desk,&out)) { }
}
int main(void) {
    HelpDesk desk;
    Request out;
    initialize_helpdesk(&desk);
    if (!add_request(&desk,2,"A",10) || !add_request(&desk,0,"B",20) || !add_request(&desk,1,"C",30) || !add_request(&desk,0,"D",40)) { destroy_helpdesk(&desk); return 1; }
    printf("Richieste: %d\n",count_requests(&desk));
    while (process_request(&desk,&out)) printf("Elaborata: %s (%d)\n",out.code,out.duration);
    printf("Richieste: %d\n",count_requests(&desk));
    return 0;
}
