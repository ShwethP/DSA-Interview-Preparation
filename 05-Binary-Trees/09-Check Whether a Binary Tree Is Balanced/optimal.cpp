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
int checkHeight(Node *root)
{
    // Empty subtree is balanced and has height 0
    if (root == nullptr)
        return 0;

    // Check left subtree
    int left = checkHeight(root->left);

    // If left subtree is unbalanced
    if (left == -1)
        return -1;

    // Check right subtree
    int right = checkHeight(root->right);

    // If right subtree is unbalanced
    if (right == -1)
        return -1;

    // Check current node's height difference
    if (abs(left - right) > 1)
        return -1;

    // Return height if balanced
    return 1 + max(left, right);
}

bool isBalanced(Node *root)
{
    return checkHeight(root) != -1;
}

int main()
{
    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);

    root->left->left->left = new Node(6);
    root->left->left->left->left = new Node(7);

    cout << isBalanced(root) << endl;

    return 0;
}