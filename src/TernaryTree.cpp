#include "TernaryTree.h"

#include <algorithm>
#include <iostream>
#include <utility>
#include <limits>

TernaryTree::TernaryTree()
    : root(nullptr),
      nodeCount(0)
{
}

TernaryTree::~TernaryTree() { destroy(root); }

TernaryTree::TernaryTree(const TernaryTree& other) : root(clone(other.root)), nodeCount(other.nodeCount) {}

TernaryTree& TernaryTree::operator=(const TernaryTree& other)
{
    if (this != &other) { TernaryTree temp(other); swap(temp); }
    return *this;
}

TernaryTree::TernaryTree(TernaryTree&& other) noexcept : root(other.root), nodeCount(other.nodeCount)
{
    other.root = nullptr;
    other.nodeCount = 0;
}

TernaryTree& TernaryTree::operator=(TernaryTree&& other) noexcept
{
    if (this != &other)
    {
        destroy(root);
        root = other.root;
        nodeCount = other.nodeCount;
        other.root = nullptr;
        other.nodeCount = 0;
    }
    return *this;
}

TernaryTree::Node* TernaryTree::clone(const Node* node) const
{
    if (!node) return nullptr;
    Node* copy = new Node{node->leftKey, node->rightKey, node->hasSecondKey, nullptr, nullptr, nullptr};
    try
    {
        copy->left = clone(node->left);
        copy->middle = clone(node->middle);
        copy->right = clone(node->right);
    }
    catch (...) { destroy(copy); throw; }
    return copy;
}

void TernaryTree::swap(TernaryTree& other) noexcept
{
    std::swap(root, other.root);
    std::swap(nodeCount, other.nodeCount);
}

void TernaryTree::destroy(Node* node)
{
    if(node == nullptr)
    {
        return;
    }

    destroy(node -> left);
    destroy(node -> middle);
    destroy(node -> right);

    delete node;
}

void TernaryTree::insert(int key)
{
    insert(root, key);
}

void TernaryTree::insert(Node*& node, int key)
{
    if(node == nullptr)
    {
        node = new Node;

        node -> leftKey = key;
        node->rightKey = 0;

        node -> hasSecondKey = false;

        node -> left = nullptr;
        node -> middle = nullptr;
        node -> right = nullptr;

        ++nodeCount;

        return;
    }

    // node has space

    if(!node -> hasSecondKey)
    {
        if(key == node -> leftKey)
        {
            return;
        }

        node -> rightKey = key;

        if(node -> rightKey < node -> leftKey)
        {
            std::swap(node -> leftKey, node -> rightKey);
        }

        node->hasSecondKey = true;

        ++nodeCount;

        return;
    }

    if(key == node->leftKey)
    {
        return;
    }
    
    if(key == node->rightKey)
    {
        return;
    }

    // full node

    if(key < node -> leftKey)
    {
        insert(node -> left, key);
    }
    else if(key > node -> rightKey)
    {
        insert(node -> right, key);
    }
    else
    {
        insert(node -> middle, key);
    }
}

int TernaryTree::height() const
{
    return height(root);
}

int TernaryTree::height(Node* node) const
{
    if(node == nullptr)
    {
        return 0;
    }

    return 1 +
        std::max(
            {
                height(node->left),
                height(node->middle),
                height(node->right)
            }
        );
}

int TernaryTree::size() const
{
    return nodeCount;
}

bool TernaryTree::empty() const
{
    return root == nullptr;
}

bool TernaryTree::contains(Node* node, int key) const
{
    if(node == nullptr)
    {
        return false;
    }

    if(key == node -> leftKey)
    {
        return true;
    }

    if(node -> hasSecondKey &&
       key == node -> rightKey)
    {
        return true;
    }

    if(key < node -> leftKey)
    {
        return contains(node -> left, key);
    }

    if(node -> hasSecondKey &&
       key > node -> rightKey)
    {
        return contains(node -> right, key);
    }

    return contains(node->middle,key);
}

bool TernaryTree::contains(int key) const
{
    return contains(root, key);
}

void TernaryTree::inorder() const
{
    inorder(root);

    std::cout << '\n';
}

void TernaryTree::inorder(Node* node) const
{
    if(node == nullptr)
    {
        return;
    }

    inorder(node -> left);

    std::cout
        << node -> leftKey
        << ' ';

    inorder(node -> middle);

    if(node -> hasSecondKey)
    {
        std::cout
            << node -> rightKey
            << ' ';
    }

    inorder(node->right);
}

bool TernaryTree::validateNode(const Node* node, long long lower, long long upper,
                               int& keyCount, int& nodeCount) const
{
    if (node == nullptr) return true;
    if (node->leftKey <= lower || node->leftKey >= upper) return false;

    ++keyCount;
    ++nodeCount;

    if (node->hasSecondKey)
    {
        if (node->rightKey <= node->leftKey || node->rightKey >= upper) return false;
        ++keyCount;
    }
    else if (node->middle != nullptr || node->right != nullptr)
    {
        return false;
    }

    if (!validateNode(node->left, lower, node->leftKey, keyCount, nodeCount))
        return false;

    if (node->hasSecondKey
        && !validateNode(node->middle, node->leftKey, node->rightKey, keyCount, nodeCount))
        return false;

    if (node->hasSecondKey
        && !validateNode(node->right, node->rightKey, upper, keyCount, nodeCount))
        return false;

    return true;
}

bool TernaryTree::validateInvariants() const
{
    int keyCount = 0;
    int actualNodeCount = 0;
    return validateNode(root, std::numeric_limits<long long>::lowest(),
                        std::numeric_limits<long long>::max(), keyCount, actualNodeCount)
        && keyCount == nodeCount && actualNodeCount <= keyCount;
}
