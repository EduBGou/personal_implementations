#include "rbTree.hpp"
#include <vector>

using namespace std;

int main()
{
    RBTree *tree = new RBTree();
    vector<int> insertList = {5, 3, 4, 8, 2, 15};
    for (int i : insertList)
    {
        tree->insert(i);
    }
    tree->print();
}