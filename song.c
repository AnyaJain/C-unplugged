#include "song.h"
#include <stdlib.h>
#include <string.h>

Song *create_song(int ID, const char *title, const char *artist, const char *album, int duration) {
    Song *new_song = malloc(sizeof(Song));
    if (!new_song) return NULL;

    new_song->ID=ID;
    
    new_song->title = malloc(strlen(title) + 1);
    strcpy(new_song->title, title);

    new_song->artist = malloc(strlen(artist) + 1);
    strcpy(new_song->artist, artist);

    new_song->album = malloc(strlen(album) + 1);
    strcpy(new_song->album, album);

    new_song->duration = duration;
    new_song->next = NULL;

    return new_song;
}


void print_song(const Song *s) {
    if (!s) return;
    printf("Title: %s | Artist: %s", s->title, s->artist);
    if (s->album) printf(" | Album: %s", s->album);
    if (s->duration) printf(" | Duration: %d sec\n", s->duration);
}

void print_songs(const Song *head) {
    if (!head) {
        printf("(No songs in library)\n");
        return;
    }
    const Song *temp = head;
    int i=1;
    while (temp) {
        printf("%d. ", i);
        print_song(temp);
        temp = temp->next;
        i++;
    }
}

/*
void print_songs_forward(Song *head) {
    Song *arr[500];
    int count = 0;

    while (head) {
        arr[count++] = head;
        head = head->next;
    }

    for (int i = count - 1; i >= 0; i--) {
        print_song(arr[i]);
    }
}
*/

void free_song(Song *s) {
    if (!s) return;
    free(s->title);
    free(s->artist);
    free(s->album);
    free(s);
}

void free_songs(Song *head) {
    Song *temp;
    while (head) {
        temp = head->next;
        free_song(head);
        head = temp;
    }
}

