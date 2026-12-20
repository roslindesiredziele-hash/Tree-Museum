#ifndef BST_H
#define BST_H

class BST
{
    private:

    struct Node
    {
        int key;

        Node* left;
        Node* right;
    };

    Node* root;

    int nodeCount;

    void insert(Node*&, int);

    int height(const Node*) const;

    static void destroy(Node*);
    Node* clone(const Node*) const;
    void swap(BST&) noexcept;

    void remove(Node*&, int);

    Node* findMin(Node*) const;

    public:

    BST();

    ~BST();
    BST(const BST&);
    BST& operator=(const BST&);
    BST(BST&&) noexcept;
    BST& operator=(BST&&) noexcept;

    void insert(int);

    int height() const;

    int size() const;

    bool empty() const;

    void remove(int);
};

#endif