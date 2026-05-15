#include <stdio.h>
#include "playlist.h"
#include <stdlib.h>
#include <string.h>
#include "queue.h"

QueueNode *create_queue() {
    QueueNode *head = malloc(sizeof(QueueNode));
    head->song = NULL;
    head->next = head;
    head->prev = head;
    head->size = 0;
    return head;
} //this every time main is run and before everything is loaded?

void enqueue(QueueNode *head, Song *song) {
    QueueNode *node = malloc(sizeof(QueueNode));
    node->song = song;
    node->size = -1;

    // insert at end (before head)
    QueueNode *last = head->prev;
    last->next = node;
    node->prev = last;
    node->next = head;
    head->prev = node;

    head->size++;
}

void add_playlist_to_queue(QueueNode *queue, Playlist *p) {
    if (!p || !p->songs) {
        printf("Playlist empty or invalid.\n");
        return;
    }

    PlaylistNode *cur = p->songs;
    while (cur) {
        enqueue(queue, cur->song);
        cur = cur->next;
    }

    printf("Added entire playlist \"%s\" to the queue.\n", p->name);
}


void dequeue(QueueNode *head, Song *song) {
    QueueNode *temp = head->next;
    while (temp != head) {
        if (temp->song == song) {
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
            free(temp);
            head->size--;
            return;
        }
        temp = temp->next;
    }
}

void dequeue_by_index(QueueNode *head, int index) {
    if (!head || head->size <= 0) {
        printf("Queue is empty.\n");
        return;
    }

    if (index < 1 || index > head->size) {
        printf("Invalid index.\n");
        return;
    }

    QueueNode *current = head->next; // skip head
    int i = 1;
    while (i < index && current != head) {
        current = current->next;
        i++;
    }

    if (current == head) {
        printf("Index out of bounds.\n");
        return;
    }

    // Unlink the node
    current->prev->next = current->next;
    current->next->prev = current->prev;

    free(current);
    head->size--;
}

void play_next(QueueNode **current) {
    if (!*current) return;
    *current = (*current)->next;
    if ((*current)->size!=-1) *current = (*current)->next;
    printf("Now playing: ");
    print_song((*current)->song);
}

void play_prev(QueueNode **current) {
    if (!*current) return;
    *current = (*current)->prev;
    if ((*current)->size!=-1) *current = (*current)->prev;
    printf("Now playing: ");
    print_song((*current)->song);
}

void print_queue(QueueNode *head) {
    printf("Queue (size = %d):\n", head->size);
    QueueNode *temp = head->next;
    int i = 1;
    while (temp != head) {
        printf("%d. ", i++);
        print_song(temp->song);
        temp = temp->next;
    }
}

void free_queue(QueueNode *head) {
    QueueNode *curr = head->next;
    while (curr != head) {
        QueueNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(head);
}


