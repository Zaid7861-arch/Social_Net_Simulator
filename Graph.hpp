#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "AVLTREE.hpp" // Bringing in your timeline engine!
#include <string>
#include <vector>
#include <unordered_map> 
#include <iostream>


struct UserNode {
    std::string username;
    AVL_TREE timeline;              // Every user gets their own AVL Tree
    std::vector<UserNode*> friends; // Adjacency list: pointers to their direct friends

    // Constructor to quickly create a new user
    UserNode(std::string name) {
        username = name;
        // Note: You don't need to initialize the timeline here, 
        // your AVL_TREE() constructor automatically runs!
    }
};

// 2. Define the Social Network Graph blueprint
class Graph {
private:
    // The HashMap Loophole: Maps a string username directly to their Node pointer
    std::unordered_map<std::string, UserNode*> network;

public:
    // Constructor
    Graph();

    // Core User Management
    void addUser(std::string username);
    void addFriend(std::string user1, std::string user2);
    void listfriends(std::string username);
    // The 2nd-degree connection BFS we discussed yesterday
    void suggestFriends(std::string username,int n);
    int degree_of_separation(std::string username1 , std::string username2);
    // Wrappers to find a user and interact with their specific timeline
    void addPost(std::string username, std::string post);
    void outputPosts(std::string username, int n);
    void displayTimeline(std::string username);
};

#endif 