#include <iostream>
#include <string>
using namespace std;

/*  STACK FOR UNDO (USED BY DLL)  */

const int MAX = 100;

struct DeletedSong {
    string title;
    string artist;
    int duration;
};

class Stack {
private:
    DeletedSong arr[MAX];
    int top;

public:
    Stack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    void push(string t, string a, int d) {
        if (top == MAX - 1) return;
        arr[++top] = {t, a, d};
    }

    DeletedSong pop() {
        return arr[top--];
    }
};

/*  ARRAY-BASED PLAYLIST (COMPARISON ONLY) 
   NOTE:
   This implementation is included only for analytical comparison.
   It is NOT used in the final system due to:
   - Fixed size limitation
   - Costly deletions (element shifting)
   - Index instability during navigation and undo
*/

struct SongArray {
    string title;
    string artist;
    int duration;
};

class PlaylistArray {
private:
    SongArray songs[MAX];
    int size;
    int currentIndex;

public:
    PlaylistArray() {
        size = 0;
        currentIndex = -1;
    }

    void addSong(string t, string a, int d) {
        if (size == MAX) {
            cout << "Array playlist full.\n";
            return;
        }
        songs[size++] = {t, a, d};
        if (currentIndex == -1)
            currentIndex = 0;
    }

    void deleteSong(string title) {
        for (int i = 0; i < size; i++) {
            if (songs[i].title == title) {

                // ❌ Array limitation:
                // Deletion requires shifting all elements
                for (int j = i; j < size - 1; j++) {
                    songs[j] = songs[j + 1];
                }

                size--;

                if (currentIndex >= size)
                    currentIndex = size - 1;

                cout << "Song deleted (Array).\n";
                return;
            }
        }
        cout << "Song not found (Array).\n";
    }

    void playCurrent() {
        if (currentIndex == -1) return;
        cout << "Now Playing (Array): "
             << songs[currentIndex].title << endl;
    }

    void nextSong() {
        if (currentIndex + 1 < size) {
            currentIndex++;
            playCurrent();
        } else {
            cout << "No next song (Array).\n";
        }
    }

    void prevSong() {
        if (currentIndex > 0) {
            currentIndex--;
            playCurrent();
        } else {
            cout << "No previous song (Array).\n";
        }
    }
    void displayPlaylist() {
    if (size == 0) {
        cout << "Array playlist is empty.\n";
        return;
    }

    cout << "\n--- ARRAY PLAYLIST ---\n";
    for (int i = 0; i < size; i++) {
        cout << i << ". "
             << songs[i].title << " - "
             << songs[i].artist << endl;
    }
}

};

/*  DOUBLY LINKED LIST PLAYLIST (FINAL SYSTEM)  */

struct Song {
    string title;
    string artist;
    int duration;
    Song* prev;
    Song* next;

    Song(string t, string a, int d) {
        title = t;
        artist = a;
        duration = d;
        prev = NULL;
        next = NULL;
    }
};

class Playlist {
private:
    Song* head;
    Song* tail;
    Song* current;
    Stack undoStack;

    Song* split(Song* head) {
        Song* fast = head;
        Song* slow = head;

        while (fast->next && fast->next->next) {
            fast = fast->next->next;
            slow = slow->next;
        }

        Song* second = slow->next;
        slow->next = NULL;
        if (second) second->prev = NULL;

        return second;
    }

    Song* merge(Song* first, Song* second) {
        if (!first) return second;
        if (!second) return first;

        if (first->title <= second->title) {
            first->next = merge(first->next, second);
            if (first->next) first->next->prev = first;
            first->prev = NULL;
            return first;
        } else {
            second->next = merge(first, second->next);
            if (second->next) second->next->prev = second;
            second->prev = NULL;
            return second;
        }
    }

    Song* mergeSort(Song* head) {
        if (!head || !head->next)
            return head;

        Song* second = split(head);

        head = mergeSort(head);
        second = mergeSort(second);

        return merge(head, second);
    }

public:
    Playlist() {
        head = tail = current = NULL;
    }

    void addSong(string title, string artist, int duration) {
        Song* newSong = new Song(title, artist, duration);

        if (!head) {
            head = tail = current = newSong;
        } else {
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong;
        }
        cout << "Song added successfully.\n";
    }

    void deleteSong(string title) {
        Song* temp = head;

        while (temp) {
            if (temp->title == title) {

                undoStack.push(temp->title, temp->artist, temp->duration);

                if (temp == head)
                    head = temp->next;

                if (temp == tail)
                    tail = temp->prev;

                if (temp->prev)
                    temp->prev->next = temp->next;

                if (temp->next)
                    temp->next->prev = temp->prev;

                if (current == temp)
                    current = head;

                delete temp;
                cout << "Song deleted (DLL, Undo available).\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Song not found.\n";
    }

    void undoDelete() {
        if (undoStack.isEmpty()) {
            cout << "Nothing to undo.\n";
            return;
        }

        DeletedSong ds = undoStack.pop();
        addSong(ds.title, ds.artist, ds.duration);
        cout << "Last deleted song restored.\n";
    }

    void playCurrent() {
        if (!current) {
            cout << "Playlist is empty.\n";
            return;
        }
        cout << "Now Playing: " << current->title
             << " by " << current->artist << endl;
    }

    void nextSong() {
        if (current && current->next) {
            current = current->next;
            playCurrent();
        } else {
            cout << "No next song available.\n";
        }
    }

    void prevSong() {
        if (current && current->prev) {
            current = current->prev;
            playCurrent();
        } else {
            cout << "No previous song available.\n";
        }
    }

    void displayPlaylist() {
        Song* temp = head;
        cout << "\n--- PLAYLIST ---\n";
       while (temp) {
            int minutes = temp->duration / 60;
            int seconds = temp->duration % 60;

            cout << temp->title << " - " << temp->artist
                 << " (" << minutes << ":";

            if (seconds < 10)
                cout << "0";

            cout << seconds << ")\n";
            temp = temp->next;
        }
    }

    void sortPlaylist() {
        head = mergeSort(head);

        tail = head;
        while (tail && tail->next)
            tail = tail->next;

        current = head;
        cout << "Playlist sorted alphabetically.\n";
    }
};


int main() {

    // ARRAY DEMO
    // PlaylistArray arr;

    // arr.addSong("Believer", "Imagine Dragons", 210);
    // arr.addSong("Numb", "Linkin Park", 185);
    // arr.addSong("Faded", "Alan Walker", 200);

    // arr.displayPlaylist();

    // arr.deleteSong("Numb");

    // // After deletion, elements are shifted
    // arr.displayPlaylist();

    // arr.nextSong();
    // arr.prevSong();
    
    
    
    

    // DLL PLAYLIST

    Playlist p;
    int choice;
    string title, artist;
    int duration;
    cout<<"======================= MUSIC PLAYLIST MANAGER ======================="<<endl;
    do {
        cout<<"\n-------------------------- Main Menu --------------------------"<< endl;
        cout << "\n1. Add Song\n2. Delete Song\n3. Undo Delete\n4. Play Current\n5. Next\n6. Previous\n7. Display\n8. Sort\n0. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Title: ";
            getline(cin, title);
            cout << "Artist: ";
            getline(cin, artist);
            cout << "Duration: ";
            cin >> duration;
            p.addSong(title, artist, duration);
            break;

        case 2:
            cout << "Title to delete: ";
            getline(cin, title);
            p.deleteSong(title);
            break;

        case 3:
            p.undoDelete();
            break;

        case 4:
            p.playCurrent();
            break;

        case 5:
            p.nextSong();
            break;

        case 6:
            p.prevSong();
            break;

        case 7:
            p.displayPlaylist();
            break;

        case 8:
            p.sortPlaylist();
            break;
        }
    } while (choice != 0);

    return 0;
}
