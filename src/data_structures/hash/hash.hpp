#pragma once

#include <vector>
#include <string>
#include "node.hpp"

using namespace std;

class Hash
{
private:
    size_t hashSize{0};
    size_t nodeAmount{0};
    Node **nodeVec;
    Node *getNode(string key) const;
    Node *insertNode(string key, string value);

public:
    Hash();
    Hash(unsigned int size);
    unsigned int hornerStrHash(string string) const;
    vector<Node> getElements();
    string toString() const;
    string getValue(string key) const;
    void deleteNode(string key);
    void setNode(string key, string value);
    int getAmount() const;
    int getSize() const;
    void hashResize(size_t newSize);
    ~Hash();
};