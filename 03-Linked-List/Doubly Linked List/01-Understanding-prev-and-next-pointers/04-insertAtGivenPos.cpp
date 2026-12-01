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

Node *insertAtPos(Node *first, int val, int pos)
{
    if (pos < 1)
        return first;

    Node *newNode = new Node(val);

    // Empty list
    if (first == nullptr)
    {
        if (pos == 1)
            return newNode;

        delete newNode;
        return first;
    }

    // Insert at beginning
    if (pos == 1)
    {
        newNode->next = first;
        first->prev = newNode;
        return newNode;
    }

    Node *temp = first;

    // Reach node just before required position
    for (int i = 1; i < pos - 1 && temp != nullptr; i++)
    {
        temp = temp->next;
    }

    // Invalid position
    if (temp == nullptr)
    {
        delete newNode;
        return first;
    }

    Node *nextNode = temp->next;

    newNode->prev = temp;
    newNode->next = nextNode;

    temp->next = newNode;

    if (nextNode != nullptr)
    {
        nextNode->prev = newNode;
    }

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

    int val = 12, pos = 5;
    Node *result = insertAtPos(first, val, pos);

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