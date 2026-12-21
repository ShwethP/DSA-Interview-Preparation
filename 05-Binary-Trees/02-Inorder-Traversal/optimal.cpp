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

void inorder(Node *root)
{
    if (root == nullptr)
        return;

    // Traverse left subtree using recursion cause Completely traverse the left subtree.
    inorder(root->left);

    // Process current node
    cout << root->data << endl;

    // Traverse right subtree using recursion cause completely tranverse the right subtree
    inorder(root->right);
}
int main()
{
    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);
    inorder(root);

    return 0;
}