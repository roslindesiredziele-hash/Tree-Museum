#ifndef TERNARYTREE_H
#define TERNARYTREE_H

class TernaryTree
{
private:

    struct Node
    {
        int leftKey;
        int rightKey;

        bool hasSecondKey;

        Node* left;
        Node* middle;
        Node* right;
    };

    Node* root;

    int nodeCount;

    void insert(Node*&, int);

    static void destroy(Node*);
    Node* clone(const Node*) const;
    void swap(TernaryTree&) noexcept;
    bool validateNode(const Node*, long long, long long, int&, int&) const;

    int height(Node*) const;

    bool contains(Node* node, int key) const;

    void inorder(Node*) const;

public:

    TernaryTree();

    ~TernaryTree();
    TernaryTree(const TernaryTree&);
    TernaryTree& operator=(const TernaryTree&);
    TernaryTree(TernaryTree&&) noexcept;
    TernaryTree& operator=(TernaryTree&&) noexcept;

    void insert(int);

    int height() const;

    int size() const;

    bool empty() const;

    bool validateInvariants() const;

    bool contains(int) const;

    void inorder() const;
};

#endif