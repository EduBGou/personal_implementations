#include <iostream>

using namespace std;

class Node
{
public:
    int val = 0;
    Node *left = nullptr;
    Node *right = nullptr;

    Node(int val)
    {
        this->val = val;
    }
    Node(int val, Node *right, Node *left)
    {
        this->val = val;
        this->left = left;
        this->right = right;
    }
};

class BSTree
{
private:
    Node *root = nullptr;

    void insertHelper(Node *node, int const &val)
    {
        if (val < node->val)
        {
            if (node->left == nullptr)
                node->left = new Node(val);
            else
                insertHelper(node->left, val);
            return;
        }
        if (node->right == nullptr)
            node->right = new Node(val);
        else
            insertHelper(node->right, val);
    }

    Node *searchFromNode(Node *node, int const &val)
    {
        if (node == nullptr)
            return nullptr;

        if (node->val == val)
            return node;

        if (val < node->val)
            return searchFromNode(node->left, val);

        return searchFromNode(node->right, val);
    }

    Node *searchParentFromNode(Node *node, int const &val)
    {
        if (node == nullptr || node->val == val)
            return nullptr;

        if (val < node->val)
        {
            if (node->left != nullptr && node->left->val == val)
                return node;
            return searchParentFromNode(node->left, val);
        }

        if (node->right != nullptr && node->right->val == val)
            return node;
        return searchParentFromNode(node->right, val);
    }

    void printFromNode(Node *node, int level = 0)
    {
        if (node == nullptr)
            return;

        printFromNode(node->right, level + 1);

        for (int i = 0; i < level; i++)
            cout << "    ";

        cout << node->val << '\n';

        printFromNode(node->left, level + 1);
    }

public:
    void insert(int val)
    {
        if (root == nullptr)
            root = new Node(val);
        else
            insertHelper(root, val);
    }

    Node *search(int const &val) { return searchFromNode(root, val); }

    void remove(int val)
    {
        auto node = searchFromNode(root, val);

        if (node == nullptr)
            return;

        auto parent = searchParentFromNode(root, val);

        Node **newChild = node == root ? &root : nullptr;

        if (newChild == nullptr)
            newChild = node == parent->left ? &parent->left : &parent->right;

        if (node->left != nullptr)
        {
            *newChild = node->left;
            Node *current = node->left;
            while (current->right != nullptr)
                current = current->right;
            current->right = node->right;
        }
        else
            *newChild = node->right;
    }

    void print() { printFromNode(this->root); }
};