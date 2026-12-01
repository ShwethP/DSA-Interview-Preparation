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

Node *deleteAtPos(Node *first, int pos)
{
    if (pos < 1 || first == nullptr)
        return first;

    // Delete head
    if (pos == 1)
    {
        Node *temp = first;
        first = first->next;

        if (first != nullptr)
            first->prev = nullptr;

        delete temp;
        return first;
    }

    Node *temp = first;

    // Reach node just before the required position
    for (int i = 1; i < pos - 1 && temp != nullptr; i++)
    {
        temp = temp->next;
    }

    if (temp == nullptr || temp->next == nullptr)
        return first;

    Node *nodetoDelete = temp->next;
    Node *nextNode = nodetoDelete->next;

    temp->next = nextNode;

    if (nextNode != nullptr)
        nextNode->prev = temp;

    delete nodetoDelete;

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

    int pos = 7;
    Node *result = deleteAtPos(first, pos);

    // Traverse
    Node *temp1 = result;

    while (temp1 != nullptr)
    {
        cout << temp1->data << " " << endl;
        temp1 = temp1->next;
    }

    // Delete all nodes
    while (result != nullptr)
    {
        Node *nextNode = result->next;
        delete result;
        result = nextNode;
    }

    return 0;
}