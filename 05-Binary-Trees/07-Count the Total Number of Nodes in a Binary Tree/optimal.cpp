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

int countNodes(Node *root)
{
    // Base condition
    if (root == nullptr)
        return 0;

    Node *temp = root;

    int left = countNodes(temp->left);

    int right = countNodes(temp->right);

    return 1 + right + left;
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
    cout << countNodes(root) << endl;

    return 0;
}