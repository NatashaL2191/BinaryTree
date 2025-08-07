#ifndef BST_H
#define BST_H

#include "BTNode.h"
#include <string>
#include <unordered_set>

template <typename T>
class BST {
public:
    BST();


    // START ASSIGNMENT 4 FUNCTIONS TO IMPLEMENT

    ~BST();
    BST(const BST<T>& other);
    bool find_target(const T& val) const;
    int get_height() const;
   
    
    // END ASSIGNMENT 4 FUNCTIONS TO IMPLEMENT


    bool empty() const;

    void insert(const T& val);

    void preorder() const;
    void inorder() const;
    void postorder() const;

    void print() const;

    const T& get_min() const; //returns the minimum value in BST

    BTNode<T>* search(const T& val);
    BTNode<T>* search_parent(const T& val);

    void delete_node(const T& val);

private:
    BTNode<T>* root;
    void preorder(BTNode<T>* node) const;
    void inorder(BTNode<T>* node) const;
    void postorder(BTNode<T>* node) const;

    void print(const std::string& prefix, const BTNode<T>* node, bool isRight) const;

    void delete_leaf(BTNode<T>* child, BTNode<T>* parent);
    void delete_one_child(BTNode<T>* child, BTNode<T>* parent);
    void delete_two_children(BTNode<T>* node);

    const T& get_min(BTNode<T>* node) const;
    void destroy_Tree(BTNode<T>* node);
    BTNode<T>* copy_tree(BTNode<T>* node);
    int get_height(BTNode<T>* node) const;
    bool find_target_util(BTNode<T>* node, const T& val, std::unordered_set<T>& seen) const;
};

#endif
