#include <stdio.h>
#include "playlist.h"
#include <stdlib.h>
#include <string.h>

Playlist *createplaylist (const char *name){
    Playlist *playlist = malloc(sizeof(Playlist));
    playlist->name = malloc(strlen(name) + 1);
    strcpy(playlist->name, name);
    playlist->songs = NULL;
    playlist->next = NULL;
    return playlist;
}

void add_to_playlist (Playlist *playlist, Song *song){
        if (!playlist || !song) return;

    PlaylistNode *newNode = malloc(sizeof(PlaylistNode));

    newNode->song = song;
    newNode->next = NULL;

    if (playlist->songs == NULL) playlist->songs = newNode;
    else {
        PlaylistNode *temp = playlist->songs;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
}

void delete_from_playlist(Playlist *playlist, Song *song) {
    if (!playlist || !song || !playlist->songs) return;

    PlaylistNode *temp = playlist->songs;
    PlaylistNode *prev = NULL;

    while (temp != NULL) {
        if (temp->song == song) {
            if (prev == NULL) {
                playlist->songs = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

void delete_from_playlist_by_index(Playlist *playlist, int index) {
    if (!playlist || !playlist->songs || index <= 0) return;

    PlaylistNode *current = playlist->songs;
    PlaylistNode *prev = NULL;

    int i = 1;
    while (current && i < index) {
        prev = current;
        current = current->next;
        i++;
    }

    if (!current) {
        printf("Invalid index.\n");
        return;
    }

    // Remove the node
    if (!prev) {
        // first node
        playlist->songs = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
}


void free_playlists(Playlist *head) {
    while (head) {
        PlaylistNode *songNode = head->songs;
        while (songNode) {
            PlaylistNode *nextNode = songNode->next;
            free(songNode);
            songNode = nextNode;
        }
        free(head->name);
        Playlist *next = head->next;
        free(head);
        head = next;
    }
}

void print_playlist(const Playlist *playlist) {
    if (!playlist) {
        printf("Playlist does not exist.\n");
        return;
    }

    //printf("\nPlaylist: %s\n", playlist->name);
    if (!playlist->songs) {
        printf("Playlist's empty, add songs!!\n\n");
        return;
    }

    PlaylistNode *temp = playlist->songs;
    int i = 1;
    while (temp != NULL) {
        printf("%d. ", i++);
        print_song(temp->song);
        temp = temp->next;
    }
}

void print_all_playlists(Playlist *head) {
    if (!head) {
        printf("No playlists available.\n");
        return;
    }

    printf("\nPlaylists:\n");

    int index = 1;
    Playlist *current = head;

    while (current) {
        printf("%d. %s\n", index, current->name);
        print_playlist(current);
        current = current->next;
        index++;
        printf("\n");
    }
}

