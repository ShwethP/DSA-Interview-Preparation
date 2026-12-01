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

    Node *temp1 = first;

    while (temp1 != nullptr)
    {
        Node *temp2 = temp1->next;

        while (temp2 != nullptr)
        {
            if (temp1->data == temp2->data)
            {
                // delete the second occurence
                // no need to check for if the node is first node so easy
                Node *toDelete = temp2;
                Node *prevNode = temp2->prev;
                Node *nextNode = temp2->next;
                if (nextNode != nullptr)
                {
                    nextNode->prev = prevNode;
                }
                prevNode->next = nextNode;

                temp2 = nextNode;
                delete toDelete;
            }
            else
            { // putting this under else cause we have already adavanced temp2 in if block
                temp2 = temp2->next;
            }
        }

        temp1 = temp1->next;
    }

    return first;
}

int main()
{
    Node *first = new Node(10);
    Node *second = new Node(2);
    Node *third = new Node(10);
    Node *fourth = new Node(10);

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