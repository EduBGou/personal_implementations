#include "rbTree.hpp"
#include <vector>

using namespace std;

int main()
{
    RBTree *tree = new RBTree();
    vector<int> insertList = {40, 30, 50, 70, 60, 80, 65, 90, 47, 37, 49, 48};
    for (int i : insertList)
    {
        cout << "\ninsert: " << i << endl;
        tree->insert(i);
        tree->print();
    }
}