#ifndef QUEUE_H
#define QUEUE_H

#include "song.h"
#include "playlist.h"

typedef struct QueueNode {
    Song *song; //head will have null
    struct QueueNode *next;
    struct QueueNode *prev; //head both point to itself //in the beginning?
    int size; // only relevant in head node, others -1
} QueueNode;

// creation
QueueNode *create_queue();      

void enqueue(QueueNode *head, Song *song);
void add_playlist_to_queue(QueueNode *queue, Playlist *p);
void dequeue(QueueNode *head, Song *song);
void dequeue_by_index(QueueNode *head, int index);
void play_next(QueueNode **current);
void play_prev(QueueNode **current);
void print_queue(QueueNode *head);
void free_queue(QueueNode *head);

#endif
