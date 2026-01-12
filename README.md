# Music Playlist Manager

## Project Overview

A comprehensive C++ music playlist management system that demonstrates advanced data structures and algorithms. The project implements a **Doubly Linked List (DLL)** based playlist with full CRUD operations, undo functionality, and song sorting capabilities.

## Features

### Core Functionality
- **Add Songs**: Add songs to the playlist with title, artist, and duration
- **Delete Songs**: Remove songs from the playlist with undo capability
- **Undo Delete**: Restore the last deleted song using a Stack data structure
- **Play Songs**: Navigate through the playlist with play, next, and previous controls
- **Display Playlist**: View all songs in the playlist with formatted duration display
- **Sort Playlist**: Sort songs alphabetically by title using Merge Sort algorithm

### Data Structures Used

1. **Doubly Linked List (DLL)** - Primary playlist implementation
   - Efficient O(1) insertion and deletion
   - Bidirectional traversal (next/previous navigation)
   - Dynamic memory allocation

2. **Stack** - Undo functionality
   - Stores deleted songs for recovery
   - LIFO (Last In, First Out) data structure
   - Maximum capacity: 100 deleted songs

3. **Merge Sort Algorithm** - Playlist sorting
   - Time complexity: O(n log n)
   - Stable sorting preserving equal elements' relative order

### Comparison Analysis

The code includes an **Array-based playlist implementation** for analytical comparison, demonstrating:
- Fixed size limitations
- Costly O(n) deletions requiring element shifting
- Index instability during operations

This comparison highlights why the DLL implementation is superior for playlist management.

## Menu Options

```
1. Add Song       - Insert a new song into the playlist
2. Delete Song    - Remove a song (supports undo)
3. Undo Delete    - Restore the last deleted song
4. Play Current   - Display the currently playing song
5. Next           - Move to the next song
6. Previous       - Move to the previous song
7. Display        - Show all songs in the playlist
8. Sort           - Sort playlist alphabetically
0. Exit           - Close the application
```

## Getting Started

### Prerequisites
- C++ compiler (C++11 or later)
- Standard C++ library

### Compilation & Execution

#### Using g++
```bash
g++ -o playlist_manager index.cpp
./playlist_manager
```

#### Using Visual Studio
```bash
cl index.cpp
playlist_manager.exe
```

#### Using clang
```bash
clang++ -o playlist_manager index.cpp
./playlist_manager
```

## Example Usage

```
Add Song:
  Title: Believer
  Artist: Imagine Dragons
  Duration: 210

Add Song:
  Title: Numb
  Artist: Linkin Park
  Duration: 185

Display Playlist:
  - Believer - Imagine Dragons (3:30)
  - Numb - Linkin Park (3:05)

Sort Playlist (alphabetically):
  - Believer - Imagine Dragons (3:30)
  - Numb - Linkin Park (3:05)

Delete Song:
  Title: Believer
  (Song deleted with undo available)

Undo Delete:
  (Song restored)
```

## Technical Details

### Time Complexities
| Operation | Complexity |
|-----------|-----------|
| Add Song | O(1) |
| Delete Song | O(n) |
| Find Song | O(n) |
| Sort Playlist | O(n log n) |
| Play/Navigate | O(1) |
| Undo | O(1) |

### Space Complexity
- **Playlist**: O(n) where n = number of songs
- **Undo Stack**: O(n) for storing deleted songs (max 100)

## Code Structure

```cpp
DeletedSong (struct)  - Represents deleted song for undo
Stack (class)         - Manages undo operations
Song (struct)         - DLL node containing song data
Playlist (class)      - Main DLL-based playlist manager
PlaylistArray (class) - Array implementation (comparison only)
```

## Class Methods

### Playlist Class
- `addSong()` - Add song to end of playlist
- `deleteSong()` - Remove song and store in undo stack
- `undoDelete()` - Restore last deleted song
- `playCurrent()` - Display current song
- `nextSong()` - Move to next song
- `prevSong()` - Move to previous song
- `displayPlaylist()` - Print all songs with formatted duration
- `sortPlaylist()` - Sort songs using merge sort

### Utility Functions
- `split()` - Merge sort helper for finding middle node
- `merge()` - Merge sort helper for combining sorted lists
- `mergeSort()` - Recursive merge sort implementation

## Project Learning Outcomes

This project demonstrates:
- ✅ Doubly Linked List implementation and manipulation
- ✅ Stack data structure for undo functionality
- ✅ Merge Sort algorithm on linked lists
- ✅ Dynamic memory management in C++
- ✅ Bidirectional list traversal
- ✅ Data structure comparison and analysis
- ✅ Interactive console menu system

## Author

**HAMZA Iqbal Sharref**

## License

This project is provided as-is for educational purposes.

## Future Enhancements

Potential improvements for future versions:
- File I/O to save/load playlists
- Search functionality by artist or album
- Playlist categorization (genres)
- Shuffle mode
- Play duration statistics
- Queue management
- Graphical User Interface (GUI)
- Database integration

---

**Note:** This is an academic project demonstrating data structures and algorithms in C++. It serves as a comparison between different data structure implementations for playlist management.
