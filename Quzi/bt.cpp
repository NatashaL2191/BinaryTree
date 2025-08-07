#include <iostream>
#include <queue>
#include <string>

template <typename T>
class Node
{
public:
  T data; // many literatures use key for data
  Node<T> *left;
  Node<T> *right;

  Node(const T &value) : data(value), left(nullptr), right(nullptr) {}
};

template <typename T>
class BinaryTree
{
public:
  Node<T> *root;

  BinaryTree() : root(nullptr) {}

  int count_leaves(Node<T>* node){
    // TODO: implement this helper function
    // return the number of leaf nodes in the given tree represented as 
    // a pointer node pointing to the root of a binary tree
    if (node == nullptr)
    {
      return 0;
    }
    else if (node->left == nullptr && node->right == nullptr)
    {
      return 1;
    }
    else
    {
      return count_leaves(node->left) + count_leaves(node->right);
    }    
  }
  int count_leaves(){
    return count_leaves(root);
  }

  void draw(std::string indent, Node<T> *tree, char sign = ' ')
  {
    if (tree)
    {
      draw(indent + "   ", tree->right, ',');
      std::cout << indent + sign + "--" << tree->data << std::endl;
      draw(indent + "   ", tree->left, '`');
    }
  }

  void draw()
  {
    draw("", root);
    std::cout << std::endl;
  }
};

int main()
{
  BinaryTree<char> tree;

  tree.root = new Node<char>('A');
  tree.root->left = new Node<char>('B');
  tree.root->right = new Node<char>('C');
  tree.root->left->left = new Node<char>('D');
  tree.root->left->right = new Node<char>('E');
  tree.root->left->right->left = new Node<char>('G');
  tree.root->left->right->right = new Node<char>('H');
  tree.root->right->right = new Node<char>('F');
  tree.root->right->right->left = new Node<char>('I');
  tree.draw();

  std::cout << "The number of leaf nodes: " << tree.count_leaves() << std::endl;

  return 0;
}