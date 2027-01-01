#include "BST.h"
#include "AVL.h"
#include "TernaryTree.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <utility>
#include <vector>

int main()
{
    // Exercise all four AVL insertion rotation cases explicitly.
    {
        const std::vector<std::vector<int>> rotationCases = {
            {30, 20, 10}, // LL
            {10, 20, 30}, // RR
            {30, 10, 20}, // LR
            {10, 30, 20}, // RL
        };

        for (const auto& sequence : rotationCases)
        {
            AVL tree;
            for (int key : sequence)
            {
                tree.insert(key);
                assert(tree.validateInvariants());
            }
        }
    }

    {
        BST original;
        for (int key : {4, 2, 6, 1, 3, 5, 7}) { original.insert(key); assert(original.validateInvariants()); }
        BST copied(original);
        assert(copied.size() == 7 && copied.height() == 3 && copied.validateInvariants());

        original.remove(4);
        assert(original.size() == 6 && copied.size() == 7);
        assert(original.validateInvariants() && copied.validateInvariants());

        BST assigned;
        assigned.insert(100);
        assigned = copied;
        assigned = assigned;
        assert(assigned.size() == 7);

        BST moved(std::move(copied));
        assert(moved.size() == 7 && copied.empty() && copied.size() == 0);
        copied.insert(42);
        assert(copied.size() == 1);

        BST moveAssigned;
        moveAssigned.insert(-1);
        moveAssigned = std::move(moved);
        assert(moveAssigned.size() == 7 && moved.empty());
        moveAssigned = std::move(moveAssigned);
        assert(moveAssigned.size() == 7);
    }

    {
        AVL original;
        for (int key = 1; key <= 1000; ++key) { original.insert(key); assert(original.validateInvariants()); }
        AVL copied(original);
        assert(copied.size() == 1000 && copied.height() == original.height());
        assert(copied.validateInvariants());
        assert(copied.contains(500));

        original.remove(500);
        assert(!original.contains(500) && copied.contains(500));
        assert(original.validateInvariants() && copied.validateInvariants());

        for (int key = 1; key <= 499; ++key) { original.remove(key); assert(original.validateInvariants()); }
        assert(original.size() == 500 && original.validateInvariants());
        assert(original.height() <= 14);

        AVL assigned;
        assigned = copied;
        assigned = assigned;
        assert(assigned.size() == 1000 && assigned.contains(500));

        AVL moved(std::move(copied));
        assert(moved.size() == 1000 && copied.empty() && copied.size() == 0);
        copied.insert(2000);
        assert(copied.contains(2000));

        AVL moveAssigned;
        moveAssigned = std::move(moved);
        assert(moveAssigned.size() == 1000 && moved.empty());
        moveAssigned = std::move(moveAssigned);
        assert(moveAssigned.size() == 1000);
    }

    {
        TernaryTree original;
        for (int key : {5, 2, 8, 1, 3, 7, 9, 4, 6}) { original.insert(key); assert(original.validateInvariants()); }
        TernaryTree copied(original);
        assert(copied.size() == 9 && copied.height() == original.height());
        assert(copied.validateInvariants());
        for (int key : {1, 2, 3, 4, 5, 6, 7, 8, 9}) assert(copied.contains(key));

        original.insert(10);
        assert(original.validateInvariants() && copied.validateInvariants());
        assert(original.contains(10) && !copied.contains(10));
        assert(copied.size() == 9);

        TernaryTree assigned;
        assigned = copied;
        assigned = assigned;
        assert(assigned.size() == 9 && assigned.contains(6));

        TernaryTree moved(std::move(copied));
        assert(moved.size() == 9 && copied.empty() && copied.size() == 0);
        copied.insert(42);
        assert(copied.contains(42));

        TernaryTree moveAssigned;
        moveAssigned = std::move(moved);
        assert(moveAssigned.size() == 9 && moved.empty());
        moveAssigned = std::move(moveAssigned);
        assert(moveAssigned.size() == 9);
    }

    { BST ascending; for(int k=0;k<20000;++k) ascending.insert(k); assert(ascending.size()==20000); assert(ascending.height()==20000); assert(ascending.contains(19999)); assert(!ascending.contains(20000)); assert(ascending.validateInvariants()); for(int k=0;k<20000;k+=2) ascending.remove(k); assert(ascending.size()==10000 && ascending.validateInvariants()); }
    { BST descending; for(int k=20000;k>0;--k) descending.insert(k); assert(descending.height()==20000); assert(descending.contains(1) && descending.contains(20000)); assert(descending.validateInvariants()); }
    return 0;
}
