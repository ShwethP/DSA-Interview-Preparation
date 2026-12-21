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

vector<vector<int>> levelOrder(Node *root)
{
    vector<vector<int>> result;

    if (root == nullptr)
        return result;

    queue<Node *> q;

    q.push(root);

    while (!q.empty())
    {
        int size = q.size();

        vector<int> level;

        for (int i = 0; i < size; i++)
        {
            Node *temp = q.front();
            q.pop();

            level.push_back(temp->data);
            if (temp->left != nullptr)
            {
                q.push(temp->left);
            }
            if (temp->right != nullptr)
            {
                q.push(temp->right);
            }
        }

        // Store this completed level
        result.push_back(level);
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
    root->right->right = new Node(6);
    root->left->left->left = new Node(7);
    root->left->left->right = new Node(8);
    vector<vector<int>> result = levelOrder(root);

    for (auto row : result)
    {
        for (auto element : row)
        {
            cout << element << " ";
        }
        cout << endl;
    }

    return 0;
}