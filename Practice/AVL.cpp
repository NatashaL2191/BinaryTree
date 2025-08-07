#include <iostream>
using namespace std;

class Node{
    public: 
        int key;
        Node *left;
        Node *right;
        int height;
        Node* insert(Node*, int);
};

int height(Node*N){
    if(N==NULL){
        return 0;
    }
    return N->height;  
}

//get the max of two integers
int max(int a, int b){
    return(a>b)? a:b;
}

Node* newNode(int key){
    Node*node = new Node();
    node->key = key;
    node->left = NULL;
    node->right= NULL;
    node->height = 1;//new node is initally 
    return node;
}

//rotate subtree rooted with y
Node *rightRotate(Node*y){
    Node *x = y->left;
    Node*T2 = x->right;
    //perform rotation
    x->right= y;
    y->left = T2;
    //update heights
    y->height = max(height(y->left),height(y->right))+1;
    x->height = max(height(x->left),height(x->right))+1;
    //return the root
    return x;

}

Node *leftRotate(Node*y){
    Node *x = y->right;
    Node *T1 = x->left;
    //perform rotation
    x->left = y;
    y->right= T1;
    //update height
    y->height = max(height(y->right), height(y->left))+1;
    x->height = max(height(x->right), height(x->left))+1;

    return x;

}


int getBalance(Node *N){
    if (N == NULL)
        return 0;
    return height(N->left)-height(N->right);
}

Node*insert(Node*node, int key){
    //perform normal bst rotation
    if (node == NULL)
        return(newNode(key));
    if(key<node->key)
        node->left = insert(node->left, key);
    else if (key> node->key)
        node->right = insert (node->right,key);
    else //equal keys not allowed
        return node;

    //update height of ancester node
    node->height = 1+ max(height(node->left),height(node->right));
    //get balance factor of ancestor node to check if unbalanced
    int balance = getBalance(node);

    //left left case
    if(balance > 1 && key<node->left->key)
        return rightRotate(node);
    //right right case
    if(balance < -1 && key>node->right->key)
        return leftRotate(node);
    //left right case
    if(balance > 1 && key > node->left->key)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    //Right left case
    if(balance < -1 && key < node->right->key)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    //return the unchanged node pointer
    return node;

}

void preOrder(Node *root){
    if(root!=NULL){
        cout << root->key << endl;
        preOrder(root->left);
        preOrder(root->right);
    }
}

void printpreorder(Node *root){
    if(root != NULL){

        cout<< root->key << " ";
        printpreorder(root->left);
        printpreorder(root->right);

    }
}

Node* minValueNode(Node* node){
    Node* current = node;
    //loop down to find the left most leaf
    while(current->left != NULL)
        current = current->left;
    return current;
}




Node* deleteNode(Node* root, int key) {
    if (root == NULL)
        return root;

    // Perform standard BST delete
    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        // Node with one child or no child
        if (root->left == NULL || root->right == NULL) {
            Node* temp = root->left ? root->left : root->right;

            // No child case
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else {
                // One child case
                *root = *temp; // Copy the contents
            }

            delete temp;
        }
        else {
            // Node with two children
            Node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }

    // If the tree had only one node
    if (root == NULL)
        return root;

    // Update height
    root->height = 1 + max(height(root->left), height(root->right));

    // Get balance
    int balance = getBalance(root);

    // Left Left
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // Left Right
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right Right
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // Right Left
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}


int main(){
    
    Node* root = NULL;

    root = insert(root, 9);
    root = insert(root, 5);
    root = insert(root, 10);
    root = insert(root, 0);
    root = insert(root, 6);
    root = insert(root, 11);
    root = insert(root, -1);
    root = insert(root, 1);
    root = insert(root, 2);

    root = deleteNode(root, 10);

    printpreorder(root); // should print keys in preorder



}
