# C++ Social Network Simulator

A high-performance, command-line social network simulator built entirely from scratch in C++. This project models a social graph where users can connect, post updates, find shortest connection paths, and receive friend recommendations based on mutual connections.

# Technical Architecture

This engine was built to handle data efficiently without relying on pre-built database solutions:
* User Graph (Adjacency List): Implemented using an `std::unordered_map` for O(1) user lookups, with an adjacency list (`std::vector`) to track undirected friend connections.
* Timeline Engine (AVL Tree): Every user is assigned their own custom-built, self-balancing AVL Tree. Posts are automatically sorted chronologically upon insertion in $O(\log n)$ time, allowing for instant generation of perfectly ordered timelines.
* Network Analysis (BFS): Utilizes a Breadth-First Search algorithm to calculate the shortest "degrees of separation" between any two disconnected users.
* Recommendation Engine: Uses a 2-hop graph traversal with an `std::unordered_set` for fast filtering to recommend friends based on mutual connection counts, breaking ties alphabetically.

## 🚀 How to Compile and Run

Make sure you have a C++ compiler (like `g++`) installed. Open your terminal in the project directory and run:

```bash
# 1. Compile the source code
g++ main.cpp Graph.cpp AVLTREE.cpp -o social_net

# 2. Launch the simulator
./social_net.exe  # (Use ./social_net on Mac/Linux)