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
    /* TODO */
    return 0;
}
int total_duration(const Song *head) {
    /* TODO */
    return 0;
}
int remove_last_song(Playlist *playlist, const char *title) {
    /* TODO */
    return 0;
}
void print_playlist(const Playlist *playlist) {
    Song *p = playlist->head;
    while (p != NULL) { printf("%s: %d\n",p->title,p->duration); p = p->next; }
}
void destroy_playlist(Playlist *playlist) {
    Song *p;
    while (playlist->head != NULL) { p = playlist->head; playlist->head = p->next; free(p); }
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
