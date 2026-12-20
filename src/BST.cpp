#include "BST.h"
#include <utility>
#include <limits>

BST::BST():
     root(nullptr),
    nodeCount(0)
{

}

BST::~BST() { destroy(root); }

BST::BST(const BST& other) : root(clone(other.root)), nodeCount(other.nodeCount) {}

BST& BST::operator=(const BST& other)
{
    if (this != &other) { BST temp(other); swap(temp); }
    return *this;
}

BST::BST(BST&& other) noexcept : root(other.root), nodeCount(other.nodeCount)
{
    other.root = nullptr;
    other.nodeCount = 0;
}

BST& BST::operator=(BST&& other) noexcept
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

BST::Node* BST::clone(const Node* node) const
{
    if (!node) return nullptr;
    Node* copy = new Node{node->key, nullptr, nullptr};
    try { copy->left = clone(node->left); copy->right = clone(node->right); }
    catch (...) { destroy(copy); throw; }
    return copy;
}

void BST::swap(BST& other) noexcept
{
    std::swap(root, other.root);
    std::swap(nodeCount, other.nodeCount);
}

void BST::destroy(Node* node)
{
    if(node == nullptr)
    {
        return;
    }

    destroy(node -> left);
    destroy(node -> right);

    delete node;
}

void BST::insert(int key)
{
    insert(root, key);
}

void BST::insert(Node*& node, int key)
{
    if (node == nullptr)
    {
        node = new Node;

        node -> key = key;

        node -> left = nullptr;
        node -> right = nullptr;

        ++nodeCount;

        return;
    }

    if (key < node -> key)
    {
        insert(node -> left, key);
    }
    else if (key > node -> key)
    {
        insert(node -> right, key);
    }
}


int BST::height() const
{
    return height(root);
}

int BST::height(const Node* node) const
{
    if (node == nullptr)
    {
        return 0;
    }

    int leftHeight = height(node -> left);

    int rightHeight = height(node -> right);

    if (leftHeight > rightHeight)
    {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}

int BST::size() const
{
    return nodeCount;
}

bool BST::empty() const
{
    return root == nullptr;
}

void BST::remove(int key)
{
    remove(root, key);
}

BST::Node* BST::findMin(Node* node) const
{
    while(node -> left != nullptr)
    {
        node = node -> left;
    }

    return node;
}

void BST::remove(Node*& node, int key)
{
    if(node == nullptr)
    {
        return;
    }

    if(key < node -> key)
    {
        remove(node -> left, key);
    }
    else if(key > node -> key)
    {
        remove(node -> right, key);
    }
    else
    {
        // no children

        if(node -> left == nullptr && node -> right == nullptr)
        {
            delete node;

            node = nullptr;

            --nodeCount;
        }

        // only right child

        else if(node -> left == nullptr)
        {
            Node* temp = node;

            node = node -> right;

            delete temp;

            --nodeCount;
        }

        // only left child

        else if(node -> right == nullptr)
        {
            Node* temp = node;

            node = node -> left;

            delete temp;

            --nodeCount;
        }

        // two children

        else
        {
            Node* successor = findMin(node -> right);

            node -> key = successor -> key;

            remove(node -> right, successor -> key);
        }
    }
}

bool BST::validateNode(const Node* node, long long lower, long long upper, int& count) const
{
    if (node == nullptr) return true;
    if (node->key <= lower || node->key >= upper) return false;
    ++count;
    return validateNode(node->left, lower, node->key, count)
        && validateNode(node->right, node->key, upper, count);
}

bool BST::validateInvariants() const
{
    int count = 0;
    return validateNode(root, std::numeric_limits<long long>::lowest(),
                        std::numeric_limits<long long>::max(), count)
        && count == nodeCount;
}
