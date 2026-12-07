#define RED 'R'
#define BLACK 'B'

#define LEFT 'L'
#define RIGHT 'R'

#include <iostream>
#include <utility>

using namespace std;

// 1- Cada nó é vermelho ou preto.
// 2- A raiz e as NIL são pretas.
// 3- Um nó vermelho nunca possui um filho vermelho.
// 4- Para qualquer nó, todos os caminhos descendentes até folhas NIL possuem a mesma quantidade de nós pretos.
// 5- Novos nós são vermelhos, mas podem ser recoloridos.

class Node
{
public:
    int val = 0;
    Node *left = nullptr;
    Node *right = nullptr;
    Node *parent = nullptr;
    char c = RED;

    Node()
    {
        this->c = BLACK;
    }

    Node(int val, Node *parent, Node *nil)
    {
        this->val = val;
        this->parent = parent;
        this->left = nil;
        this->right = nil;
    }

    Node(int val, char c, Node *nil)
    {
        this->val = val;
        this->c = c;
        this->left = nil;
        this->right = nil;
    }
};

class RBTree
{
private:
    Node *nil = new Node();
    Node *root = nil;

    void rotate_right(Node *child)
    {
        auto grand = child->parent->parent;
        if (child->right != nil)
            child->right->parent = child->parent;

        child->parent->left = child->right;
        child->parent->parent = child;
        child->parent->c = BLACK;
        child->right = child->parent;
        child->left->c = BLACK;

        child->c = RED;
        if (grand == nullptr)
        {
            root = child;
            child->c = BLACK;
            child->parent = nullptr;
            return;
        }

        if (child->parent == grand->left)
            grand->left = child;

        else
            grand->right = child;

        child->parent = grand;
    }

    void rotate_left(Node *child)
    {
        auto grand = child->parent->parent;
        if (child->left != nil)
            child->left->parent = child->parent;

        child->parent->right = child->left;
        child->parent->parent = child;
        child->parent->c = BLACK;
        child->left = child->parent;
        child->right->c = BLACK;

        child->c = RED;
        if (grand == nullptr)
        {
            root = child;
            child->c = BLACK;
            child->parent = nullptr;
            return;
        }

        if (child->parent == grand->right)
            grand->right = child;

        else
            grand->left = child;

        child->parent = grand;
    }

public:
    void insert(int val)
    {
        if (root == nil)
        {
            root = new Node(val, BLACK, nil);
            return;
        }

        auto parent = insertHelper(val, root);
        assure_constraints(parent, val);
    }

    void assure_constraints(Node *parent, int val)
    {
        if (parent == root)
            return;

        Node *grand = parent->parent;

        if (parent->c == BLACK)
            return;

        Node *uncle;
        if (parent == grand->left)
            uncle = grand->right;
        else
            uncle = grand->left;

        if (uncle->c == RED)
        {
            uncle->c = BLACK;
            parent->c = BLACK;
            if (grand != root)
            {
                grand->c = RED;
                assure_constraints(grand, parent->val);
            }
        }

        if (parent == grand->left)
        {
            if (val > parent->val)
            {
                rotate_left(parent->right);
                rotate_right(parent->parent);
            }
            else
                rotate_right(parent);

            return;
        }

        if (val < parent->val)
        {
            rotate_right(parent->left);
            rotate_left(parent->parent);
        }
        else
            rotate_left(parent);
    }

    Node *insertHelper(int val, Node *parent)
    {
        if (val < parent->val)
        {

            if (parent->left != nil)
                return insertHelper(val, parent->left);

            parent->left = new Node(val, parent, nil);
            return parent;
        }

        if (val > parent->val)
        {
            if (parent->right != nil)
                return insertHelper(val, parent->right);

            parent->right = new Node(val, parent, nil);
            return parent;
        }

        throw __cpp_exceptions;
    }

    void print()
    {
        printFromNode(this->root);
    }

    void printFromNode(Node *node, int level = 0)
    {
        if (node == nil)
            return;

        printFromNode(node->right, level + 1);

        for (int i = 0; i < level; i++)
            cout << "    ";

        cout << node->val << '\n';

        printFromNode(node->left, level + 1);
    }
};