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

Node *deleteAtEnd(Node *first)
{
    if (first == nullptr)
        return first;

    // Only one node
    if (first->next == nullptr)
    {
        delete first;
        return nullptr;
    }

    Node *temp = first;

    // Reach the last node's previous node
    while (temp->next->next != nullptr)
    {
        temp = temp->next;
    }

    Node *del = temp->next;

    temp->next = nullptr;

    delete del;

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

    Node *result = deleteAtEnd(first);

    // Traverse
    Node *temp1 = result;

    while (temp1 != nullptr)
    {
        cout << temp1->data << " " << endl;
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