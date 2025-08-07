#include "BST.h"
#include "BST.cpp"
  
#include <iostream>


int main() {
    
    // 1. Create BST object of integers dynamically in the heap
    BST<int>* tree1 = new BST<int>();

    // 2. Insert the following values to the created tree
    int values[] = {65, 35, 103, 23, 49, 77, 144, 11, 30, 46, 53, 72, 84, 130, 143, 145};
    for (int val : values) {
        tree1->insert(val);
    }

    std::cout << "Original Tree:\n";
    tree1->print();

    // 3. Create a second BST object of integers dynamically using the copy constructor
    BST<int>* tree2 = new BST<int>(*tree1);

    // 4. Delete the first created object
    delete tree1;

    // 5. Print the second object
    std::cout << "\nCopied Tree:\n";
    tree2->print();

    // 6. Call find_target method with the following values
    int targets[] = {84, 43, 76, 143, 45};
    for (int t : targets) {
        std::cout << "find_target(" << t << "): " << (tree2->find_target(t) ? "true" : "false") << "\n";
    }

    // 7. Call and print the result of get_height method
    std::cout << "Height of copied tree: " << tree2->get_height() << "\n";

    // 8. Delete the second object
    delete tree2;

    return 0;
}


