# Social Network System

A console-based social network simulation built in **C++** using **Graph Data Structures and Algorithms**.  
The project models users as nodes and friendships as edges, allowing exploration of relationships and communities inside the network.

---

## Features

- Create and remove users
- Add and remove friendships
- Display user friend lists
- Explore connected users using **Breadth-First Search (BFS)**
- Detect communities using **Depth-First Search (DFS)**
- Find the shortest connection path between two users
- Suggest friends based on mutual connections
- Find mutual friends between users
- Save and load network data from files

---

## Algorithms & Data Structures

This project demonstrates practical usage of:

- Graph Representation using Adjacency Lists
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Connected Components Detection
- Shortest Path in Unweighted Graphs
- STL Containers:
  - `unordered_map`
  - `vector`
  - `queue`
  - `set`
  - `unordered_set`

---

## Technologies Used

- **C++**
- **CMake**
- Standard Template Library (STL)

---

## Project Structure

```txt
SocialNetwork/
│
├── include/
│   ├── App.h
│   └── SocialNetwork.h
│
├── src/
│   ├── main.cpp
│   ├── App.cpp
│   └── SocialNetwork.cpp
│
├── README.md
├── .gitignore
└── CMakeLists.txt
```

---

## Build & Run (Windows / MinGW)


```bash
mkdir build
cd build
cmake ..
mingw32-make
SocialNetwork.exe
```

---

## Example Menu

```text
====================================
        SOCIAL NETWORK SYSTEM
====================================

1. Create User
2. Add Friendship
3. View Friends
4. Explore Network
5. Find Connection Path
6. Show Communities
7. Suggest Friends
8. Mutual Friends
9. Remove Friendship
10. Remove User
11. Save Network
12. Load Network
13. Display Saved File
14. Show Menu Again
0. Exit
```

---

## Example Use Cases

- Simulating a small social media platform
- Understanding graph traversal algorithms
- Practicing STL and file handling in C++
- Educational demonstration for Data Structures courses

---

## Conclusion

This project reinforces core concepts of graph algorithms and data structures through a real-world social network simulation.