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

Node *deleteAtBegin(Node *first)
{
    if (first == nullptr)
    {
        return first;
    }

    Node *temp = first;
    first = first->next;

    // Only update prev if another node exists
    if (first != nullptr)
    {
        first->prev = nullptr;
    }

    delete temp;

    return first;
}

int main()
{
    Node *first = new Node(5);
    Node *second = new Node(10);
    Node *third = new Node(15);
    Node *fourth = new Node(20);

    first->next = second;
    second->prev = first;
    second->next = third;
    third->prev = second;
    third->next = fourth;
    fourth->prev = third;

    Node *result = deleteAtBegin(first);

    // Traverse
    Node *temp1 = result;

    while (temp1 != nullptr)
    {
        cout << temp1->data << " " << endl;
        temp1 = temp1->next;
    }

    // Delete all remaining nodes
    while (result != nullptr)
    {
        Node *nextNode = result->next;
        delete result;
        result = nextNode;
    }

    return 0;
}