#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;

    Node(int val)
    {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

void preorder(Node *root)
{
    if (root == nullptr)
        return;

    // Process current node
    cout << root->data << endl;

    // Traverse left subtree using recursion cause Completely traverse the left subtree.
    preorder(root->left);
    // Traverse right subtree using recursion cause completely tranverse the right subtree
    preorder(root->right);
}
int main()
{
    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);
    preorder(root);

    return 0;
}