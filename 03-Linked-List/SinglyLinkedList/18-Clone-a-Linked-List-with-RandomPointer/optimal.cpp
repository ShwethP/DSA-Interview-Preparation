
#include <iostream>
using namespace std;

class Node
{
public:
    int val;
    Node *next;
    Node *random;

    Node(int value)
    {
        val = value;
        next = nullptr;
        random = nullptr;
    }
};

class Solution
{
public:
    Node *copyRandomList(Node *head)
    {
        if (head == nullptr)
            return nullptr;

        // STEP 1: Insert copied nodes after original nodes
        Node *curr = head;

        while (curr != nullptr)
        {
            Node *copy = new Node(curr->val);

            copy->next = curr->next;
            curr->next = copy;

            curr = copy->next;
        }

        // STEP 2: Assign random pointers
        curr = head;

        while (curr != nullptr)
        {
            if (curr->random != nullptr)
            {
                curr->next->random = curr->random->next;
            }

            curr = curr->next->next;
        }

        // STEP 3: Separate original and cloned lists
        curr = head;

        Node dummy(0);
        Node *copyCurr = &dummy;

        while (curr != nullptr)
        {
            Node *copy = curr->next;

            curr->next = copy->next;
            copyCurr->next = copy;

            copyCurr = copy;
            curr = curr->next;
        }

        return dummy.next;
    }
};
