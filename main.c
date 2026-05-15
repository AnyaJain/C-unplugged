#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "song.h"
#include "playlist.h"
#include "queue.h"
#include "memory.h"

int main() {
    Song *library = NULL;
    Playlist *playlists = NULL;
    QueueNode *queue = create_queue();

    printf("\nWelcome to Anya's C-Unplugged!\n");
    printf("Loading data...\n");

    load_memory(&library, &playlists, queue);

    int choice;

    while (1) {

        printf("\n----------------------------\n");
        printf("            MAIN MENU       \n");
        printf("----------------------------\n");
        printf("1. Show all songs\n");
        printf("2. Manage playlists\n");
        printf("3. Manage queue\n");
        printf("4. View log\n");
        printf("0. Save & exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            save_memory(library, playlists, queue);
            save_log("Saved and exited");
            printf("Goodbye!\n");
            break;
        }

//1. SHOW ALL SONGS

        else if (choice == 1) {
            printf("\nAll Songs:\n");
            print_songs(library);
        }

//2. MANAGE PLAYLISTS
        else if (choice == 2) {

            int option;
            printf("\nPlaylist Menu:\n");
            printf("1. Show playlists\n");
            printf("2. Create playlist\n");
            printf("3. Add song to playlist\n");
            printf("4. Remove song from playlist\n");
            printf("Choice: ");
            scanf("%d", &option);

            //Show playlists
            if (option == 1) {
                print_all_playlists(playlists);
            }

            //Create playlist 
            else if (option == 2) {
                char name[100];
                printf("Enter playlist name: ");

                getchar();  // remove leftover newline from previous scanf

                fgets(name, sizeof(name), stdin);   // read full line
                name[strcspn(name, "\n")] = 0;      // trim newline

                Playlist *p = createplaylist(name);
                p->next = playlists;
                playlists = p;

                save_log("Created playlist");
                printf("Playlist created.\n");
            }

            //Add song
            else if (option == 3) {
                if (!playlists) {
                    printf("No playlists yet.\n");
                    continue;
                }
                if (!library) {
                    printf("No songs available.\n");
                    continue;
                }

                print_all_playlists(playlists);
                printf("Enter playlist number: ");
                int pnum;
                scanf("%d", &pnum);

                Playlist *p = playlists;
                for (int i = 1; i < pnum && p; i++) p = p->next;
                if (!p) {
                    printf("Invalid.\n");
                    continue;
                }

                print_songs(library); //to access by number
                printf("Enter song number: ");
                int sid;
                scanf("%d", &sid);

                Song *s = library;
                int idx = 1;
                while (s && idx < sid) {
                    s = s->next;
                    idx++;
                } //

                if (!s) printf("Not found.\n");
                else {
                    add_to_playlist(p, s);
                    save_log("Added song to playlist");
                    printf("Added.\n");
                }
            }

            //Remove song
            else if (option == 4) {
                if (!playlists) {
                    printf("No playlists.\n");
                    continue;
                }

                print_all_playlists(playlists);
                printf("Enter playlist number: ");
                int pnum;
                scanf("%d", &pnum);

                Playlist *p = playlists;
                for (int i = 1; i < pnum && p; i++) p = p->next;
                if (!p) {
                    printf("Invalid playlist.\n");
                    continue;
                }

                // Show songs with indices
                print_playlist(p);

                printf("Enter song index to remove: ");
                int songIndex;
                scanf("%d", &songIndex);

                delete_from_playlist_by_index(p, songIndex);
                save_log("Removed song from playlist");
                printf("Removed song from playlist.\n");
            }

        }

//3. MANAGE QUEUE (always returns to main)
        else if (choice == 3) {
            int option;

            printf("\nQueue Menu:\n");
            printf("1. View queue\n");
            printf("2. Add to queue\n");
            printf("3. Remove from queue\n");
            printf("4. Play next\n");
            printf("5. Play previous\n");
            printf("6. Add playlist to queue\n");
            printf("Choice: ");
            scanf("%d", &option);

            if (option == 1) print_queue(queue);

            else if (option == 2) {
                print_songs(library);
                int sid;
                print_songs(library); //to access by number
                printf("Enter song number: ");
                scanf("%d", &sid);

                Song *s = library;
                int idx = 1;
                while (s && idx < sid) {
                    s = s->next;
                    idx++;
                } //
                if (s) {
                    enqueue(queue, s);
                    save_log("Added song to queue");
                }
            }

            else if (option == 3) { // Remove song from queue
                if (!queue || queue->size == 0) {
                    printf("Queue is empty.\n");
                    continue;
                }

                print_queue(queue); // Should show indices 1..n
                printf("Enter song index to remove from queue: ");
                int qindex;
                scanf("%d", &qindex);

                dequeue_by_index(queue, qindex);
                save_log("Removed song from queue");
                printf("Removed song from queue.\n");
            }

            else if (option == 4) {
                play_next(&queue);
                save_log("Played next");
            }

            else if (option == 5) {
                play_prev(&queue);
                save_log("Played previous");
            }

            else if (option == 6) {
                print_all_playlists(playlists);

                int pindex;
                printf("Enter playlist number: ");
                scanf("%d", &pindex);

                Playlist *p = playlists;
                for (int i = 1; i < pindex && p; i++) p = p->next;

                if (!p) {
                    printf("Invalid playlist.\n");
                    continue;
                }

                add_playlist_to_queue(queue, p);
                save_log("Added playlist to queue");
            }

        }

//4. SHOW LOG
        else if (choice == 4) {
            display_log();
        }
    }

    free_songs(library);
    free_playlists(playlists);
    free_queue(queue);

    return 0;
}
