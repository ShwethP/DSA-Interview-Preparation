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

vector<int> levelOrder(Node *root)
{
    vector<int> result;

    if (root == nullptr)
        return result;

    queue<Node *> q;

    q.push(root);
    while (!q.empty())
    {
        Node *temp = q.front();
        q.pop();

        result.push_back(temp->data);
        if (temp->left != nullptr)
        {
            q.push(temp->left);
        }
        if (temp->right != nullptr)
        {
            q.push(temp->right);
        }
    }

    return result;
}

int main()
{
    Node *root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);
    vector<int> result = levelOrder(root);
    for (int num : result)
    {
        cout << num << endl;
    }

    return 0;
}