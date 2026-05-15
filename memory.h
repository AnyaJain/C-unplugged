#ifndef MEMORY_H
#define MEMORY_H

#include "song.h"
#include "playlist.h"
#include "queue.h"

int load_memory(Song **library, Playlist **playlists, QueueNode *queue_head);
void save_memory(Song *library, Playlist *playlists, QueueNode *queue_head);
void save_log(char *message);
void display_log();

#endif

