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

Node *insertAtBegin(Node *first, int val)
{
    Node *newNode = new Node(val);
    if (first == nullptr)
    {
        return newNode;
    }
    Node *temp = first;
    temp->prev = newNode;
    newNode->next = temp;
    first = newNode;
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

    int val = 1;
    Node *result = insertAtBegin(first, val);

    // Traverse
    Node *temp1 = result;

    while (temp1 != nullptr)
    {
        cout << temp1->data << " " << endl;
        temp1 = temp1->next;
    }

    // Revrse Traverse
    Node *temp2 = fourth;

    while (temp2 != nullptr)
    {
        cout << temp2->data << " ";
        temp2 = temp2->prev;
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