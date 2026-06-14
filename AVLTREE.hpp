#ifndef AVLTREE_HPP
#define AVLTREE_HPP

#include <iostream>
#include <string>
// using namespace std;

struct AVLNode
{
    std :: string Post;
    AVLNode *left;
    AVLNode *right;
    int height;
    // Writing a constructor for quickly creating a node
    AVLNode(std :: string p)
    {
        Post = p;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVL_TREE
{
private:
    AVLNode *root;
    // For getting the height and balance factor these are utility function
    int getheight(AVLNode *node);
    int balance_factor(AVLNode *node);
    // Core operations
    AVLNode *leftrotate(AVLNode *node);
    AVLNode *rightrotate(AVLNode *node);
    // Inserting the user details and printing the sorted order traversal
    AVLNode *insert(AVLNode *node,std :: string post);
    void inorder(AVLNode *node);
    void reverseInorder(AVLNode* node, int& count, int limit);
public:
  AVL_TREE();
  void addPost(std :: string newPost);
  void displaytimeline();
  void displayRecentPosts(int n);
};

#endif