#include "bsTree.hpp"
#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

void printSearch(BSTree &tree, int val)
{
    Node *node = tree.search(val);

    if (node != nullptr)
        cout << "Found " << val << " at address " << node << '\n';
    else
        cout << val << " not found\n";
}

int main()
{
    BSTree tree;

    // 1. Insert elements
    cout << "=== INSERTION ===\n";

    vector<int> values = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65, 75, 90};

    for (int val : values)
        tree.insert(val);

    tree.print();
    // 2. Search existing and missing elements
    cout << "\n=== SEARCH ===\n";

    for (int val : {50, 30, 70, 20, 45, 65, 90, 100, 0})
        printSearch(tree, val);

    // 3. Remove a leaf
    cout << "\n=== REMOVE LEAF (20) ===\n";
    tree.remove(20);

    printSearch(tree, 20);
    printSearch(tree, 30);

    tree.print();

    // 4. Remove a node with one child
    cout << "\n=== REMOVE NODE WITH ONE CHILD (60) ===\n";
    tree.remove(60);

    printSearch(tree, 60);
    printSearch(tree, 65);

    tree.print();

    // 5. Remove a node with two children
    cout << "\n=== REMOVE NODE WITH TWO CHILDREN (70) ===\n";
    tree.remove(70);

    printSearch(tree, 70);
    printSearch(tree, 65);
    printSearch(tree, 80);

    tree.print();

    // 6. Remove root
    cout << "\n=== REMOVE ROOT (50) ===\n";
    tree.remove(50);

    printSearch(tree, 50);
    printSearch(tree, 30);
    printSearch(tree, 80);

    tree.print();

    // 7. Remove nonexistent element
    cout << "\n=== REMOVE NONEXISTENT ELEMENT ===\n";
    tree.remove(999);

    tree.print();

    // 8. Insert after removals
    cout << "\n=== INSERT AFTER REMOVALS ===\n";
    tree.insert(55);
    printSearch(tree, 55);
    tree.print();

    return 0;
}
