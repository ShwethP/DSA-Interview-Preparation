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

int maxValue(Node *root)
{
    // Base condition
    if (root == nullptr)
        // retuning int min cause it is possible smallest interget value and if negative exist it will take into consideration
        return INT_MIN;

    int left = maxValue(root->left);

    int right = maxValue(root->right);

    return max({root->data, right, left});
}
int main()
{
    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(13);

    root->left->left = new Node(4);
    root->left->right = new Node(25);
    root->right->right = new Node(6);
    root->left->left->left = new Node(7);
    root->left->left->right = new Node(8);
    cout << maxValue(root) << endl;

    return 0;
}