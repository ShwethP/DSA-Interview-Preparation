#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int data;
    Node *next;
    Node *prev;

    Node(int value)
    {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

vector<pair<int, int>> findPairsBrute(Node *first, int target)
{
    vector<pair<int, int>> ans;

    Node *temp1 = first;

    while (temp1 != nullptr)
    {
        Node *temp2 = temp1->next;

        while (temp2 != nullptr)
        {
            if (temp1->data + temp2->data == target)
            {
                ans.push_back({temp1->data, temp2->data});
            }

            temp2 = temp2->next;
        }

        temp1 = temp1->next;
    }

    return ans;
}
int main()
{
    Node *first = new Node(1);
    Node *second = new Node(2);
    Node *third = new Node(3);
    Node *fourth = new Node(4);

    first->next = second;
    second->prev = first;
    second->next = third;
    third->prev = second;
    third->next = fourth;
    fourth->prev = third;
    int val = 5;

    vector<pair<int, int>> v = findPairsBrute(first, val);

    for (int i = 0; i < v.size(); i++)
    {
        cout << v[i].first << " " << v[i].second << "\n";
    }

    // Traverse
    Node *temp1 = first;

    while (temp1 != nullptr)
    {
        cout << temp1->data << " ";
        temp1 = temp1->next;
    }

    // Delete all nodes
    while (first != nullptr)
    {
        Node *nextNode = first->next;
        delete first;
        first = nextNode;
    }

    return 0;
}