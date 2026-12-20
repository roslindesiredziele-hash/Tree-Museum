#include "BST.h"
#include "AVL.h"
#include "TernaryTree.h"

#include <cassert>
#include <vector>

int main()
{
    {
        BST tree;
        assert(tree.empty());
        assert(tree.height() == 0);
        for (int key : {4, 2, 6, 1, 3, 5, 7}) tree.insert(key);
        assert(tree.size() == 7);
        assert(tree.height() == 3);
        tree.remove(4);
        assert(tree.size() == 6);
    }

    {
        AVL tree;
        for (int key = 1; key <= 1000; ++key) tree.insert(key);
        assert(tree.size() == 1000);
        assert(tree.height() <= 11);
        for (int key = 1; key <= 500; ++key) tree.remove(key);
        assert(tree.size() == 500);
        assert(tree.height() <= 10);
    }

    {
        TernaryTree tree;
        assert(tree.empty());
        for (int key : {5, 2, 8, 1, 3, 7, 9}) tree.insert(key);
        assert(tree.size() == 7);
        for (int key : {1, 2, 3, 5, 7, 8, 9}) assert(tree.contains(key));
        assert(!tree.contains(100));
    }

    return 0;
}
