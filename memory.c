#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"

#define MEMORY_FILE "memory.txt"

void trim(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

int load_memory(Song **library, Playlist **playlists, QueueNode *queue_head) {
    FILE *f = fopen(MEMORY_FILE, "r");
    if (!f) {
        printf("No memory.txt found.");
        return 0;
    }    

    char type[20];

    while (fscanf(f, "%s", type) != EOF) {

        // -------- LOAD SONGS --------
        if (strcmp(type, "SONG") == 0) {
            int id, duration;
            char title[200], artist[200], album[200];

            fscanf(f, "%d", &id);
            fscanf(f, " %[^\n]", title);
            fscanf(f, " %[^\n]", artist);
            fscanf(f, " %[^\n]", album);
            fscanf(f, "%d", &duration);

            Song *s = create_song(id, title, artist, album, duration);

            // insert at head of library
            s->next = *library;
            *library = s;
        }

        // -------- LOAD PLAYLISTS --------
        else if (strcmp(type, "PLAYLIST") == 0) {
            char pname[200];
            fscanf(f, " %[^\n]", pname);

            Playlist *p = createplaylist(pname);
            p->next = *playlists;
            *playlists = p;

            // load playlist songs
            int count;
            fscanf(f, "%d", &count);

            for (int i = 0; i < count; i++) {
                int sid;
                fscanf(f, "%d", &sid);

                // find song in library
                Song *temp = *library;
                while (temp && temp->ID != sid)
                    temp = temp->next;

                if (temp) add_to_playlist(p, temp);
            }
        }

        // -------- LOAD QUEUE --------
        else if (strcmp(type, "QUEUE") == 0) {
            int count;
            fscanf(f, "%d", &count);

            for (int i = 0; i < count; i++) {
                int sid;
                fscanf(f, "%d", &sid);

                // find song
                Song *temp = *library;
                while (temp && temp->ID != sid)
                    temp = temp->next;

                if (temp) enqueue(queue_head, temp);
            }
        }
    }

    fclose(f);
    return 1;
}


void save_memory(Song *library, Playlist *playlists, QueueNode *queue_head) {
    FILE *f = fopen(MEMORY_FILE, "w");
    if (!f) {
        printf("No memory.txt found.");
        return;
    }  
    // ----- SAVE ALL SONGS -----
    for (Song *s = library; s; s = s->next) {
        fprintf(f, "SONG\n");
        fprintf(f, "%d\n%s\n%s\n%s\n%d\n", 
            s->ID, s->title, s->artist, s->album, s->duration);
    }

    // ----- SAVE ALL PLAYLISTS -----
    for (Playlist *p = playlists; p; p = p->next) {
        fprintf(f, "PLAYLIST\n%s\n", p->name);

        // count songs
        int count = 0;
        for (PlaylistNode *x = p->songs; x; x = x->next) count++;

        fprintf(f, "%d\n", count);

        for (PlaylistNode *x = p->songs; x; x = x->next)
            fprintf(f, "%d\n", x->song->ID);
    }

    // ----- SAVE QUEUE -----
    fprintf(f, "QUEUE\n");

    int count = 0;
    QueueNode *cur = queue_head->next;
    while (cur != queue_head) {
        count++;
        cur = cur->next;
    }
    fprintf(f, "%d\n", count);

    cur = queue_head->next;
    while (cur != queue_head) {
        fprintf(f, "%d\n", cur->song->ID);
        cur = cur->next;
    }

    fclose(f);
}

void save_log(char *message) {
    FILE *logfile = fopen("log.txt", "a");
    if (logfile == NULL) return;

    fprintf(logfile, "%s\n", message);

    fclose(logfile);
}

void display_log() {
    FILE *fp = fopen("log.txt", "r");
    if (!fp) {
        printf("\nNo log file found.\n");
        return;
    }

    printf("\n---- ACTIVITY LOG ----\n");

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);  // already contains newline
    }

    printf("----------------------\n");

    fclose(fp);
}
