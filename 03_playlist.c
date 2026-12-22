#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TITLE_LENGTH 50

typedef struct Song { 
    char title[TITLE_LENGTH]; 
    int duration; 
    struct Song *prev, *next; 
} Song;

typedef struct { 
    Song *head, *tail; 
} Playlist;

void initialize_playlist(Playlist *playlist) { 
    /* TODO */
    playlist->head = NULL;
    playlist->tail = NULL;
}

int insert_song(Playlist *playlist, const char *after, const char *title, int duration) {
    /*Inizializzazione del nodo da inserire con controllo spazio rimasto*/
    Song *curr, *nodo = malloc(sizeof(*nodo));
    if (nodo == NULL) {
        return 0;
    }
    /*Inserimento dati nel nuovo nodo*/
    strcpy(nodo->title, title);
    nodo->duration = duration;
    /*Lista vuota*/
    if (playlist->head == NULL) {
        nodo->prev = NULL;
        nodo->next = NULL;
        playlist->head = nodo;
        playlist->tail = nodo;
        return 1;
    }
    /*Scorrimento lista*/
    curr = playlist->head;
    while (curr != NULL && strcmp(after, curr->title) != 0) {
        curr = curr->next;
    }
    /*Titolo non trovato*/
    if (curr == NULL) {
        nodo->prev = playlist->tail;
        nodo->next = NULL;
        playlist->tail->next = nodo;
        playlist->tail = nodo;
        return 1;
    }
    /*Titolo trovato*/
    nodo->prev = curr;
    nodo->next = curr->next;
    curr->next = nodo;
    /*Controllo se il nodo è l'ultimo*/
    if (nodo->next != NULL) {
        nodo->next->prev = nodo;
    } else {
        playlist->tail = nodo;
    }

    return 1;
}
int total_duration(const Song *head) {
    if(head==NULL){
        return 0;
    }
    return head->duration + total_duration(head->next);
}
int remove_last_song(Playlist *playlist, const char *title) {
    /* TODO */
    Song *curr = playlist->tail;

    while (curr != NULL && strcmp(curr->title, title) != 0) {
        curr = curr->prev;
    }

    if (curr == NULL) {
        return 0;
    }

    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        playlist->head = curr->next;
    }

    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    } else {
        playlist->tail = curr->prev;
    }

    free(curr);
    return 1;
}
void print_playlist(const Playlist *playlist) {
    Song *p = playlist->head;
    while (p != NULL) { printf("%s: %d\n",p->title,p->duration); p = p->next; }
}
void destroy_playlist(Playlist *playlist) {
    Song *p = playlist->head;
    while (p != NULL) {
        Song *next = p->next;
        free(p);
        p = next;
    }
    playlist->head = NULL;
    playlist->tail = NULL;
}
int main(void) {
    Playlist playlist;
    initialize_playlist(&playlist);
    if (!insert_song(&playlist,"X","A",100) || !insert_song(&playlist,"A","B",200) || !insert_song(&playlist,"X","A",300) || !insert_song(&playlist,"B","C",150)) { destroy_playlist(&playlist); return 1; }
    print_playlist(&playlist);
    printf("Durata: %d\n",total_duration(playlist.head));
    remove_last_song(&playlist,"A");
    print_playlist(&playlist);
    destroy_playlist(&playlist);
    return 0;
}
