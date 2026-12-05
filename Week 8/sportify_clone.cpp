#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure representing a Song node
struct Song {
    char title[100];
    struct Song* next;
    struct Song* prev;
};

struct Song* head = NULL;
struct Song* current = NULL;

// Create a new song node
struct Song* createSong(const char* title) {
    struct Song* newSong = (struct Song*)malloc(sizeof(struct Song));
    if (!newSong) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newSong->title, title);
    newSong->next = newSong;
    newSong->prev = newSong;
    return newSong;
}

// Add a song to the end of the playlist
void addSong(const char* title) {
    struct Song* newSong = createSong(title);

    if (head == NULL) {
        head = newSong;
        current = head;
    } else {
        struct Song* tail = head->prev;
        newSong->next = head;
        newSong->prev = tail;
        tail->next = newSong;
        head->prev = newSong;
    }
    printf("Added: \"%s\"\n", title);
}

// Play the current song
void playCurrent() {
    if (current == NULL) {
        printf("\n[Playlist is empty! Add some songs first.]\n");
        return;
    }
    printf("\n>>> Now Playing: \"%s\" <<<\n", current->title);
}

// Move to the next song and ask to restart or exit at the end
void playNext() {
    if (current == NULL) {
        printf("\n[Playlist is empty!]\n");
        return;
    }

    // Check if the current song is the last song
    if (current->next == head) {
        int endChoice;
        printf("\nPlaylist has ended! Switching to the beginning, or do you want to exit?\n");
        printf("1. Restart from beginning\n");
        printf("2. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &endChoice);

        if (endChoice == 2) {
            printf("Exiting Spotify Clone. Goodbye!\n");
            exit(0);
        } else {
            printf("Restarting from the beginning...\n");
        }
    }

    current = current->next;
    playCurrent();
}

// Move to the previous song
void playPrevious() {
    if (current == NULL) {
        printf("\n[Playlist is empty!]\n");
        return;
    }
    current = current->prev;
    playCurrent();
}

// Display all songs
void displayPlaylist() {
    if (head == NULL) {
        printf("\n[Playlist is empty!]\n");
        return;
    }
    struct Song* temp = head;
    int index = 1;
    printf("\n--- Your Playlist ---\n");
    do {
        if (temp == current) {
            printf("-> %d. %s [PLAYING]\n", index, temp->title);
        } else {
            printf("   %d. %s\n", index, temp->title);
        }
        temp = temp->next;
        index++;
    } while (temp != head);
    printf("---------------------\n");
}

int main() {
    int choice;
    char title[100];

    // Sample songs
    addSong("Blinding Lights");
    addSong("Shape of You");
    addSong("Levitating");

    while (1) {
        printf("\n=== SPOTIFY CLONE ===\n");
        printf("1. Add Song\n");
        printf("2. Play Current Song\n");
        printf("3. Next Song\n");
        printf("4. Previous Song\n");
        printf("5. Show Playlist\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Song Title: ");
                scanf(" %[^\n]", title); 
                addSong(title);
                break;
            case 2:
                playCurrent();
                break;
            case 3:
                playNext();
                break;
            case 4:
                playPrevious();
                break;
            case 5:
                displayPlaylist();
                break;
            case 6:
                printf("Exiting Spotify Clone. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Try again.\n");
        }
    }
    return 0;
}
