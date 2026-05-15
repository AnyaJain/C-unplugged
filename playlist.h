#ifndef PLAYLIST_H
#define PLAYLIST_H
#include <stdio.h>
#include "song.h"

typedef struct PlaylistNode { //node for storing songs in some order
    Song *song;
    struct PlaylistNode *next; 
} PlaylistNode;

typedef struct Playlist{
    char *name;
    PlaylistNode *songs;
    struct Playlist *next;
} Playlist;

Playlist *createplaylist (const char *name);
void add_to_playlist(Playlist *playlist, Song *song);
void delete_from_playlist(Playlist *playlist, Song *song);
void delete_from_playlist_by_index(Playlist *playlist, int index);
void free_playlists(Playlist *head);
void print_playlist(const Playlist *playlist);
void print_all_playlists(Playlist *head);

#endif
