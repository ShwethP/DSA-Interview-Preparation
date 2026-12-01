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

Node *deleteAllOccurrences(Node *first, int val)
{
    Node *temp = first;

    while (temp != nullptr)
    {
        if (temp->data == val)
        {
            Node *nodetoDelete = temp;
            Node *nextNode = temp->next;

            // If deleting the head
            if (temp->prev == nullptr)
            {
                first = nextNode;
            }
            else
            {
                temp->prev->next = nextNode;
            }

            // Update previous pointer of next node
            if (nextNode != nullptr)
            {
                nextNode->prev = temp->prev;
            }

            temp = nextNode;
            delete nodetoDelete;
        }
        else
        {
            temp = temp->next;
        }
    }

    return first;
}

int main()
{
    Node *first = new Node(10);
    Node *second = new Node(10);
    Node *third = new Node(10);
    Node *fourth = new Node(10);

    first->next = second;
    second->prev = first;
    second->next = third;
    third->prev = second;
    third->next = fourth;
    fourth->prev = third;
    int val = 10;
    Node *result = deleteAllOccurrences(first, val);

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