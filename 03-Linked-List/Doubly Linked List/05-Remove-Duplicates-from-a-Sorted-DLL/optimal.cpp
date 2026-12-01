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

Node *deleteDuplicate(Node *first)
{
    if (first == nullptr)
        return first;

    Node *temp = first;

    while (temp != nullptr && temp->next != nullptr)
    {
        if (temp->data == temp->next->data)
        {
            // so store the node to delete
            Node *toDelete = temp->next;

            temp->next = toDelete->next;

            if (toDelete->next != nullptr)
            {
                toDelete->next->prev = temp;
            }
            delete toDelete;
        }
        else
            temp = temp->next;
    }

    return first;
}

int main()
{
    Node *first = new Node(1);
    Node *second = new Node(1);
    Node *third = new Node(2);
    Node *fourth = new Node(2);

    first->next = second;
    second->prev = first;
    second->next = third;
    third->prev = second;
    third->next = fourth;
    fourth->prev = third;
    Node *result = deleteDuplicate(first);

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