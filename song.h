#ifndef SONG_H //means if not defined
#define SONG_H //a variable whose existence implies that all this was defined earlier

//first two lines are not important?? THEY ARE 
#include <stdio.h>

typedef struct Song {
    int ID;
    char *title;
    char *artist;
    char *album;  // Singles will be ONE album because easy
    int duration;      
    struct Song *next; // link to next song in queue?? do i need this
} Song;

Song *create_song(int ID, const char *title, const char *artist, const char *album, int duration);

void print_song(const Song *s);
void print_songs(const Song *head);
//void print_songs_forward(Song *head);

void free_song(Song *s);
void free_songs(Song *head);

#endif
