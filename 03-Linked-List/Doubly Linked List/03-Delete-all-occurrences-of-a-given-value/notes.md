# DLL Q04 – Delete All Occurrences of a Given Value

## Problem
Delete every node containing a given value from a Doubly Linked List.

Example:

Input: `10 ⇄ 20 ⇄ 10 ⇄ 30 ⇄ 10`

Value: `10`

Output: `20 ⇄ 30`

## Approach
1. Traverse the list using `temp`.
2. If the current node doesn't match, move to the next node.
3. If it matches:
   - Save the current node's next pointer.
   - If deleting the head, update `first`.
   - Otherwise, connect the previous node to the next node.
   - Update the next node's `prev` pointer if it exists.
   - Delete the current node.
   - Continue from the saved next node.

## C++ Solution

```cpp
Node *deleteAllOccurrences(Node *first, int val)
{
    Node *temp = first;

    while (temp != nullptr)
    {
        if (temp->data == val)
        {
            Node *nodetoDelete = temp;
            Node *nextNode = temp->next;

            if (temp->prev == nullptr)
                first = nextNode;
            else
                temp->prev->next = nextNode;

            if (nextNode != nullptr)
                nextNode->prev = temp->prev;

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
```

## Important Concepts
- Always save `nextNode` before deleting the current node.
- Update both `next` and `prev` connections.
- Handle head deletion separately.
- Do not advance `temp` twice after deleting a node.
- Consecutive matching nodes must all be deleted.

## Complexity
- Time: O(N)
- Auxiliary Space: O(1)

## Edge Cases
- Empty list.
- All nodes contain the target value.
- Target appears only at the head.
- Target appears only at the tail.
- Consecutive occurrences.
- Target does not exist.