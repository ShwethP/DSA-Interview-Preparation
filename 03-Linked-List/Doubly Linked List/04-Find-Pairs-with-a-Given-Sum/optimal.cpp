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

vector<pair<int, int>> findPairs(Node *first, int val)
{
    vector<pair<int, int>> v;
    // if empty or single node
    if (first == nullptr || first->next == nullptr)
        return v;
    // so what i am thinking is we can traverser one node pointer to all the way to the end and keep one at the start and do two pointer approach
    Node *right = first;
    while (right->next != nullptr)
    {
        right = right->next;
    }
    Node *left = first;
    while (left != right && left->prev != right)
    {
        int sum = left->data + right->data;

        if (sum > val)
        {
            right = right->prev;
        }
        else if (sum < val)
        {
            left = left->next;
        }
        else
        {
            pair<int, int> p;
            p.first = left->data;
            p.second = right->data;
            v.push_back(p);
            right = right->prev;
            left = left->next;
        }
    }
    return v;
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

    vector<pair<int, int>> v = findPairs(first, val);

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