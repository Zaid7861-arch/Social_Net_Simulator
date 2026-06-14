#include"AVLTREE.hpp"
#include<iostream>
#include<limits.h>
#include<algorithm>


int AVL_TREE :: getheight(AVLNode*node){
    if(node==nullptr) return 0;
    return node->height;
}

int AVL_TREE :: balance_factor(AVLNode*node){
    if(node==nullptr) return 0;
    return getheight(node->left)-getheight(node->right);
}

AVLNode* AVL_TREE::leftrotate(AVLNode*node){
    AVLNode*y = node->right;
    AVLNode*child = y->left;
    y->left = node;
    node->right =child;

    node->height = 1+std::max(getheight(node->left),getheight(node->right));
    y->height = 1+std::max(getheight(y->left),getheight(y->right));
    return y;

}
AVLNode*AVL_TREE::rightrotate(AVLNode*node){
    AVLNode*x = node->left;
    AVLNode*child = x->right;
    x->right = node;
    node->left = child;

    node->height = 1+std::max(getheight(node->left),getheight(node->right));
    x->height = 1+std::max(getheight(x->left),getheight(x->right));
    return x;
}


AVLNode* AVL_TREE :: insert(AVLNode*root,std :: string p){
    if(root==NULL){
        return new AVLNode(p);
    }
    if(p<root->Post){
        root->left = insert(root->left,p);
    }
    else if(p>root->Post){
        root->right = insert(root->right,p);
    }
    else{
         return root;
    }
    root->height = 1+std :: max(getheight(root->left),getheight(root->right));
    int bf = balance_factor(root);
    // left left insertion
    if(bf>1 && p < root->left->Post){
        return rightrotate(root);
    }
    //rr
    if(bf<-1 && p>root->right->Post){
        return leftrotate(root);
    }
    //LR
    if(bf>1 && p>root->left->Post){
        root->left = leftrotate(root->left);
        return rightrotate(root);
    }
    //RL
    if(bf<-1 && p<root->right->Post){
        root->right=rightrotate(root->right);
        return leftrotate(root);
    }
   return root;
}
AVL_TREE::AVL_TREE(){
    root = nullptr;
}
void AVL_TREE::addPost(std :: string post){
    root = insert(root,post);
}
void AVL_TREE::inorder(AVLNode*root){
   if(root==nullptr) return;
   inorder(root->left);
   std::cout<<root->Post<<std::endl;
   inorder(root->right);
}
void AVL_TREE::displaytimeline(){
     inorder(root);
}
void AVL_TREE::reverseInorder(AVLNode* node, int& count, int limit) {
    if (node == nullptr) return;
    
    // Early exit if we've already printed N posts
    if (limit != -1 && count >= limit) return; 

    // 1. Go Right (To the absolute newest posts)
    reverseInorder(node->right, count, limit);

    // 2. Print Root (Make sure we haven't hit the limit during the right traversal)
    if (limit == -1 || count < limit) {
        std::cout << node->Post << std::endl;
        count++;
    }

    // 3. Go Left (To the older posts)
    reverseInorder(node->left, count, limit);
}
void AVL_TREE::displayRecentPosts(int n) {
    int count = 0; // Tracks how many posts we've printed so far
    reverseInorder(root, count, n);
    
    if (count == 0) {
        std::cout << "(No posts to display)" << std::endl;
    }
}