# DLL Q06 – Remove Duplicates from a Sorted Doubly Linked List

## Problem
Remove duplicate values from a sorted Doubly Linked List while keeping one occurrence of each value.

Example:

Input: `1 ⇄ 1 ⇄ 2 ⇄ 3 ⇄ 3 ⇄ 4`

Output: `1 ⇄ 2 ⇄ 3 ⇄ 4`

## Approach 1: Brute Force

Use two nested pointers:
- `temp1` selects the current node.
- `temp2` checks all subsequent nodes.
- If values match, delete `temp2`.
- Otherwise, advance `temp2`.

### Code

```cpp
Node *deleteDuplicateBrute(Node *first)
{
    Node *temp1 = first;

    while (temp1 != nullptr)
    {
        Node *temp2 = temp1->next;

        while (temp2 != nullptr)
        {
            if (temp1->data == temp2->data)
            {
                Node *toDelete = temp2;
                Node *prevNode = temp2->prev;
                Node *nextNode = temp2->next;

                prevNode->next = nextNode;

                if (nextNode != nullptr)
                    nextNode->prev = prevNode;

                temp2 = nextNode;
                delete toDelete;
            }
            else
            {
                temp2 = temp2->next;
            }
        }

        temp1 = temp1->next;
    }

    return first;
}
```

Time: O(N²)

Auxiliary Space: O(1)

## Approach 2: Optimal – Single Traversal

Because the DLL is sorted, duplicates are always adjacent.

### Logic
1. Start at the head.
2. Compare the current node with its next node.
3. If values match:
   - Delete the next node.
   - Connect the current node to the node after the duplicate.
   - Update that node's `prev` pointer.
   - Do not advance the current pointer.
4. If values differ, move forward.

### Code

```cpp
Node *deleteDuplicate(Node *first)
{
    if (first == nullptr)
        return first;

    Node *temp = first;

    while (temp != nullptr && temp->next != nullptr)
    {
        if (temp->data == temp->next->data)
        {
            Node *toDelete = temp->next;

            temp->next = toDelete->next;

            if (toDelete->next != nullptr)
                toDelete->next->prev = temp;

            delete toDelete;
        }
        else
        {
            temp = temp->next;
        }
    }

    return first;
}
```

## Important Concept

After deleting a duplicate, do not advance `temp` immediately.

There may be more consecutive duplicates.

Example:

`1 ⇄ 1 ⇄ 1 ⇄ 2`

Keep checking the same node until its next node has a different value.

## Complexity

- Time: O(N)
- Auxiliary Space: O(1)

## Brute Force vs Optimal

| Approach | Time | Auxiliary Space |
|---|---|---|
| Brute force | O(N²) | O(1) |
| Optimal | O(N) | O(1) |

## Edge Cases
- Empty DLL.
- Single node.
- No duplicates.
- All nodes have the same value.
- Multiple consecutive duplicates.
- Duplicates at the tail.