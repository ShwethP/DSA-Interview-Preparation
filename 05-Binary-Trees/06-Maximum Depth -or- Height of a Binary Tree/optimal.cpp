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

int maxDepth(Node *root)
{
    // Base condition
    if (root == nullptr)
        return 0;

    Node *temp = root;

    // Find left subtree depth
    int left = maxDepth(temp->left);

    // Find right subtree depth
    int right = maxDepth(temp->right);

    // Return the greater depth + 1
    return 1 + max(left, right);
}
int main()
{
    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->right = new Node(6);
    root->left->left->left = new Node(7);
    root->left->left->right = new Node(8);
    cout << maxDepth(root) << endl;

    return 0;
}